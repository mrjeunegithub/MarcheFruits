# Guide du jalon 1

Période : 30 novembre au 6 décembre 2026. Ce guide est une proposition de travail ; les cases de JALON1.md ne sont cochées qu'après réalisation.

## 1. Préparer le dépôt

1. Avec le groupe, ouvrir le dépôt public `mrjeunegithub/ani-4077` et vérifier la branche commune.
2. Dans chaque copie locale, lancer `git config user.email` et déclarer cette adresse sur le portail. Chaque membre utilise son propre compte Git.
3. Répartir les modules moteur et Unity dans EQUIPE.md. Les trois membres valident le croquis et les conventions de caméra.
4. Ajouter les fichiers de départ à la copie du dépôt après relecture. Déclarer l'aide de Codex dans CREDITS.md.

## 2. Construire le moteur

1. Repérer le kit Mon3D fourni et son exemple Jenga. Relever les chemins d'inclusion et bibliothèques de la version installée. Ne pas copier les dépendances lourdes dans Git.
2. Préparer le fichier Jenga à partir d'un exemple compatible : une application C++ qui compile `moteur/`, lie NKWindow, NKEvent, NKMath et les dépendances requises par le kit. Vérifier la commande de compilation sur la machine.
3. Créer la fenêtre avec `NkWindowConfig`, `NkWindow` et `Create`. Dans les exemples locaux, `NkEvents().PollEvent()` récupère les événements et `NkWindowCloseEvent` signale la fermeture. Vérifier les signatures dans le kit réellement choisi.
4. Traiter taille et fermeture. Récupérer la surface native depuis NKWindow. Écrire le contexte WGL et le chargement des fonctions OpenGL 3.3 dans `moteur/rhi/gl/` ; ne pas reprendre NKContext, GLAD ou NKRenderer.
5. Définir les types de rendu publics sans types GL dans `moteur/rhi/`. Implémenter les opérations dans la partie GL. Séparer le code de fenêtre du code graphique.
6. Écrire `outils/verifier_etancheite.ps1` : parcourir les fichiers C++ du moteur, chercher les inclusions OpenGL hors de `moteur/rhi/gl/`, afficher les chemins concernés et sortir avec un code non nul si une inclusion est interdite. Vérifier aussi les noms de types GL exposés dans les en-têtes publics. Exécuter le script sur le dépôt et sur un fichier temporaire volontairement fautif.
7. Créer une caméra avec position, lacet et tangage. Utiliser les vecteurs et matrices de NKMath après lecture des signatures locales. Convertir les événements clavier et souris en déplacement et rotation ; multiplier la vitesse par le temps écoulé.
8. Vérifier à l'écran que la caméra avance, recule et tourne. Respecter les axes de `chemin_camera.txt` et écrire dans DECISIONS.md les commandes choisies.

## 3. Préparer Unity

1. Créer un projet avec Unity 6000.3 dans `unity/`. Ajouter le modèle officiel de .gitignore Unity ; conserver Assets, Packages et ProjectSettings.
2. Créer une scène grise avec sol, allées et étals provisoires. Enregistrer la scène dans Assets.
3. Créer un fichier d'actions pour déplacement, vue et interaction. Relier les actions à un script C# de caméra.
4. Rejouer les poses de `chemin_camera.txt` avec la même convention d'axes et les mêmes temps. Valider le format avec le moteur.
5. Enregistrer une première trace du Profiler avec version, scène, machine et date. Garder la trace réelle et noter son emplacement dans MESURES.md.

## 4. Préparer la suite

Lister les maillages et textures à partager : par exemple pomme, mangue, carotte. Définir la commande de cinq articles et quantités dans un fichier commun. Les futures instances ont un identifiant stable pour être retirées sans recharger la scène.

## 5. Terminer le jalon

Chaque membre vérifie sa partie, pousse un commit utile d'au moins dix lignes et rédige son journal avec les vrais identifiants de commits. Mettre à jour les cases de JALON1.md. Pousser idéalement le samedi. Ne consigner que les mesures réellement obtenues.
