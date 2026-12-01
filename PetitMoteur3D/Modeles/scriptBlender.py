import bpy

# Nom du fichier de sortie
output_file = "C:/5A/Infographie/Rocket Race/PetitMoteur3D/modeles/Blender data/test.txt"

# Ouvre le fichier en mode écriture
with open(output_file, 'w') as file:
    # Parcours tous les objets de la scène
    for obj in bpy.data.objects:
        # Vérifie si le nom de l'objet commence par "Tree Low Poly"
        if obj.name.startswith("Tree Low Poly"):
            # Récupère le quaternion de rotation de l'objet
            quat = obj.rotation_quaternion
            # Écrit le nom de l'objet et le quaternion dans le fichier
            file.write(f"{obj.name}: {quat.x}, {quat.y}, {quat.z}, {quat.w}\n")

print(f"Les rotations ont été écrites dans le fichier : {output_file}")
