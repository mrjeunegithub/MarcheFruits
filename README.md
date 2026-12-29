# Le marché couvert et ses mille fruits

Projet S2M-02 : parcourir un marché couvert et préparer la commande du jour.
Deux versions partageront les mêmes maillages, textures et trajet caméra : moteur C++ et Unity.
Le panier montre les articles, leur prix et les quantités manquantes.

## Construction et lancement

À compléter après le premier lancement réel : commande Jenga du moteur, version du kit Mon3D et de Nkentseu, version exacte de Unity 6000.3 et procédure de build Web ou Android.
Vidéo : à produire au jalon final.

## Organisation

- `moteur/` : application C++ et interface de rendu.
- `unity/` : projet Unity, scripts et configuration.
- `assets/` : sources communes et données de la commande.
- `outils/` : contrôle des frontières de l'interface et outils de mesure.
- `chemin_camera.txt` : trajet partagé, format proposé ci-dessous.

## Règles de travail

Utiliser NKWindow, NKEvent et NKMath via le kit Mon3D ; écrire le contexte et le chargement OpenGL 3.3. Aucun GLFW, GLAD, glm, NKRHI ni NKRenderer. Ne pas inventer de mesure : consigner machine, méthode et date dans MESURES.md. Déclarer les contributions des outils dans CREDITS.md.
