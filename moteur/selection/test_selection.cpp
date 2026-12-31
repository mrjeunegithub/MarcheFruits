#include "SelectionPanier.h"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    using namespace marche;

    // Genere 2000 instances reparties sur 5 articles (400 par article)
    std::vector<InstanceFruit> etals;
    etals.reserve(2000);
    for (int i = 0; i < 2000; ++i) {
        TypeArticle art = static_cast<TypeArticle>(i % 5);
        int col = i % 50;
        int rang = i / 50;
        etals.push_back(InstanceFruit{
            static_cast<uint32_t>(i + 1),
            art,
            { -2.5f + col * 0.14f, 0.90f, -1.5f - rang * 0.14f },
            0.06f,
            true
        });
    }

    GestionnaireCommandePanier panier;
    panier.DefinirCommande(1, 1, 0, 1, 0);

    // 1. Vise la premiere pomme (index 0)
    float dist = 0.0f;
    int32_t idx = panier.DesignerParRayon(etals, {-2.5f, 0.90f, 0.0f}, {0.0f, 0.0f, -1.0f}, 3.5f, dist);
    assert(idx == 0);
    assert(panier.Ramasser(etals, idx) == StatutRamassage::Ramasse);
    assert(!etals[0].active);

    // 2. Une pomme deja complete doit etre refusee au ramassage
    assert(panier.Ramasser(etals, 5) == StatutRamassage::NonDemandeOuComplet);
    assert(etals[5].active);

    // 3. Un fruit deja ramasse n'est plus touche par le rayon
    int32_t idxApres = panier.DesignerParRayon(etals, {-2.5f, 0.90f, 0.0f}, {0.0f, 0.0f, -1.0f}, 3.5f, dist);
    assert(idxApres != 0);

    // 4. Verifie le total du panier (1 pomme = 150 FCFA, reste 2 articles manquants)
    assert(panier.TotalPanierFCFA() == 150);
    assert(panier.TotalArticlesManquants() == 2);

    std::cout << panier.ResumeTexte();
    std::cout << "TEST_SELECTION_OK instances=" << etals.size() << '\n';
    return 0;
}
