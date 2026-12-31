#pragma once
// =============================================================================
// moteur/selection/SelectionPanier.h
// Designation par rayon, ramassage d'instances sans recharger la scene
// et suivi de la commande du jour (S2M-02, jalon S5).
// Aucune dependance OpenGL/GLFW/GLM/NKRHI : integrable directement au moteur.
// =============================================================================

#include <cstdint>
#include <string>
#include <vector>

namespace marche {

enum class TypeArticle : uint8_t {
    Pomme = 0,
    Mangue = 1,
    Orange = 2,
    Tomate = 3,
    Carotte = 4,
    NbTypes = 5
};

const char *NomArticle(TypeArticle t);
int32_t PrixUnitaireFCFA(TypeArticle t);

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct InstanceFruit {
    uint32_t id = 0;
    TypeArticle article = TypeArticle::Pomme;
    Vec3 position{};
    float rayon = 0.06f;
    bool active = true; // false une fois ramasse (aucun rechargement de scene)
};

struct LigneCommande {
    TypeArticle article = TypeArticle::Pomme;
    int32_t demandee = 0;
    int32_t ramasse = 0;
    int32_t prixUnitaire = 0;

    int32_t Manque() const { return demandee > ramasse ? (demandee - ramasse) : 0; }
};

enum class StatutRamassage : uint8_t {
    Ramasse = 0,
    HorsPorteeOuInexistant = 1,
    DejaRamasse = 2,
    NonDemandeOuComplet = 3
};

class GestionnaireCommandePanier {
public:
    GestionnaireCommandePanier();

    // Configure les quantites demandees pour les 5 articles du marche.
    void DefinirCommande(int32_t pommes, int32_t mangues, int32_t oranges,
                         int32_t tomates, int32_t carottes);

    // Retourne l'index de l'instance active la plus proche touchee par le rayon, ou -1.
    int32_t DesignerParRayon(const std::vector<InstanceFruit> &instances,
                             const Vec3 &origine,
                             const Vec3 &direction,
                             float porteeMax,
                             float &outDistance) const;

    // Retire l'instance de l'etal si la commande en demande encore.
    StatutRamassage Ramasser(std::vector<InstanceFruit> &instances, int32_t indexInstance);

    int32_t TotalPanierFCFA() const;
    int32_t TotalArticlesRamasses() const;
    int32_t TotalArticlesManquants() const;
    bool CommandeComplete() const;
    std::string ResumeTexte() const;

    const std::vector<LigneCommande> &Lignes() const { return mLignes; }

private:
    std::vector<LigneCommande> mLignes;
};

} // namespace marche
