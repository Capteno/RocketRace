import os

def supprimer_fichiers_cooked_bin():
    # Récupérer le chemin du dossier actuel (où se trouve le script)
    dossier_actuel = os.getcwd()
    print(f"Recherche des fichiers *.cooked.bin dans le dossier : {dossier_actuel}")

    # Parcourir tous les dossiers et sous-dossiers
    for chemin_dossier, sous_dossiers, fichiers in os.walk(dossier_actuel):
        for fichier in fichiers:
            # Vérifier si le fichier a l'extension .cooked.bin
            if fichier.endswith(".obj_Cooked.bin") or fichier.endswith(".obj_Mesh.cache"):
                chemin_fichier = os.path.join(chemin_dossier, fichier)
                try:
                    # Supprimer le fichier
                    os.remove(chemin_fichier)
                    print(f"Supprimé : {chemin_fichier}")
                except Exception as e:
                    print(f"Erreur lors de la suppression de {chemin_fichier}: {e}")

if __name__ == "__main__":
    supprimer_fichiers_cooked_bin()
