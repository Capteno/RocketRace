# Crée une version distribuable du jeu : Package\RocketRace\ (dossier prêt à jouer) + Package\RocketRace.zip
# Usage (depuis la racine du dépôt) : powershell -ExecutionPolicy Bypass -File Tools/Package.ps1 [-NoBuild] [-NoZip]
#   -NoBuild : réutilise le build Release existant au lieu de recompiler
#   -NoZip   : ne crée que le dossier
param([switch]$NoBuild, [switch]$NoZip)
$ErrorActionPreference = 'Stop'

$root   = Split-Path $PSScriptRoot -Parent
$game   = Join-Path $root 'Game'
$bin    = Join-Path $root 'Binaries\Release'
$outDir = Join-Path $root 'Package'
$out    = Join-Path $outDir 'RocketRace'

$vs = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -prerelease -products * -property installationPath
if (-not $vs) { throw 'Visual Studio introuvable (vswhere)' }

if (-not $NoBuild) {
	& "$vs\MSBuild\Current\Bin\MSBuild.exe" (Join-Path $root 'RocketRace.sln') -t:Build -p:Configuration=Release -p:Platform=x64 -m -nologo -v:minimal
	if ($LASTEXITCODE -ne 0) { throw 'Build Release en échec' }
}
if (-not (Test-Path (Join-Path $bin 'RocketRace.exe'))) { throw "Pas d'exe dans $bin : lancer sans -NoBuild" }

if (Test-Path $out) { Remove-Item $out -Recurse -Force }

# robocopy /S : sous-dossiers non vides ; code de retour < 8 = succès
function Copy-Folder([string]$src, [string]$dst, [string[]]$excludeFiles = @(), [string[]]$excludeDirs = @()) {
	robocopy $src $dst /S /NFL /NDL /NJH /NJS /NP /XF $excludeFiles /XD $excludeDirs | Out-Null
	if ($LASTEXITCODE -ge 8) { throw "Copie échouée : $src" }
}

# Exe, DLL PhysX/FMOD, Shaders\*.cso (sans les fichiers de debug / d'analyse,
# ni UserData\ : score, imgui.ini et caches du poste de développement)
Copy-Folder $bin $out @('*.pdb', '*.lastcodeanalysissucceeded', '*.ilk', '*.iobj', '*.ipdb') @('UserData')

# Tout ce que le jeu charge à l'exécution, tel quel
Copy-Folder (Join-Path $game 'Data') (Join-Path $out 'Data')
Copy-Item (Join-Path $root 'README.md') $out

# Runtime Visual C++ app-local : le joueur n'a pas besoin d'installer vc_redist
$crt = Get-ChildItem "$vs\VC\Redist\MSVC\*\x64\Microsoft.VC*.CRT" -Directory |
	Where-Object { $_.FullName -match '\\MSVC\\\d' } | Sort-Object FullName | Select-Object -Last 1
if (-not $crt) { throw 'Runtime Visual C++ (Redist\MSVC\...\Microsoft.VC*.CRT) introuvable' }
Copy-Item (Join-Path $crt.FullName '*.dll') $out

if (-not $NoZip) {
	$zip = Join-Path $outDir 'RocketRace.zip'
	if (Test-Path $zip) { Remove-Item $zip -Force }
	tar.exe -a -c -f $zip -C $outDir RocketRace
	if ($LASTEXITCODE -ne 0) { throw 'Création du zip échouée' }
}

$size = (Get-ChildItem $out -Recurse -File | Measure-Object Length -Sum).Sum / 1MB
Write-Host ('Package prêt : {0} ({1:N0} Mo)' -f $out, $size)
