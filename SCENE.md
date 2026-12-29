# Scène proposée pour S1

Sujet imposé : S2M-02, le marché couvert et ses mille fruits. La proposition ci-dessous est à discuter avec l'équipe avant validation.

## Croquis de dessus

```text
          N / -Z
   +-------------------------+
   | étal A       étal B     |
   | pommes       mangues    |
   |                         |
   |      allée principale   |
   |        ↑ caméra         |
   | étal C       panier     |
   | légumes      commande   |
   +---------entrée----------+
```

Une toiture laisse passer une lumière directionnelle. Des auvents et des caisses délimitent les allées. Prévoir cinq articles : pommes, mangues, oranges, tomates et carottes. Répartir au moins 2 000 instances sur les étals ; conserver au moins trois maillages chargés depuis des fichiers communs.

## Interaction proposée

La commande du jour donne cinq articles et leurs quantités. La visée désigne un fruit ; une action le ramasse si la commande en demande encore. Retirer cette instance de l'étal sans recharger la scène. Le panier affiche quantités, prix et manque par article. Définir ensemble les prix et le comportement si le fruit n'est pas demandé.

## Validation S1

Faire valider le croquis, la liste d'objets, le trajet et les commandes par les trois membres. Consigner les changements dans DECISIONS.md.
