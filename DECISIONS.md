# Décisions

## S1 — à valider en équipe

Problème : partager le trajet entre les moteurs. Options : poses explicites dans un fichier texte ou animation propre à chaque moteur. Proposition : poses explicites horodatées, pour rejouer les mêmes données. Validation : en attente.

Ajouter chaque semaine le problème, deux options, le choix effectif et sa raison. Ne pas présenter cette proposition comme un choix déjà validé.

## S5 — Désignation et ramassage partagés entre le moteur C++ et Unity

- **Problème :** Les deux versions (moteur C++ et Unity) doivent permettre de désigner un fruit, le ramasser sans recharger la scène et tenir à jour la commande du jour (quantités, prix, manque) avec le même comportement.
- **Options :**
  1. Recharger la scène ou supprimer la géométrie entière à chaque fruit ramassé, avec des règles codées différemment dans chaque version.
  2. Garder une logique métier identique sur les 5 articles (`pomme`, `mangue`, `orange`, `tomate`, `carotte`), désactiver simplement l'instance ramassée (`active = false` côté C++, `SetActive(false)` côté Unity) et refuser tout ramassage lorsque la commande pour cet article est déjà complète.
- **Choix :** Option 2 (`moteur/selection/SelectionPanier.*` et `unity/MarcheFruits/Assets/Scripts/{Commandes,Marche,Joueur}.cs`).
- **Raison :** Aucun rechargement ni réallocation GPU/mémoire pendant le ramassage, test unitaire possible en C++ pur sur 2 000 instances avant même de finir `rhi/gl/`, et comportement strictement comparable lors de l'essai à l'aveugle.
