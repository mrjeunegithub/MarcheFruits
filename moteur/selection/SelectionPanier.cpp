#include "SelectionPanier.h"

#include <cmath>
#include <cstdio>

namespace marche {

namespace {

float Dot(const Vec3 &a, const Vec3 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 Sub(const Vec3 &a, const Vec3 &b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

bool Normaliser(const Vec3 &v, Vec3 &out) {
    float l2 = Dot(v, v);
    if (l2 < 1e-10f) {
        return false;
    }
    float inv = 1.0f / std::sqrt(l2);
    out = {v.x * inv, v.y * inv, v.z * inv};
    return true;
}

// Intersection analytique rayon -> sphere : retourne true si touche a t in [0, porteeMax].
bool IntersecterRayonSphere(const Vec3 &orig, const Vec3 &dirUnit,
                            const Vec3 &centre, float rayon,
                            float porteeMax, float &outT) {
    Vec3 oc = Sub(centre, orig);
    float proj = Dot(oc, dirUnit);
    if (proj < 0.0f) {
        return false;
    }
    float dist2 = Dot(oc, oc) - proj * proj;
    float r2 = rayon * rayon;
    if (dist2 > r2) {
        return false;
    }
    float decal = std::sqrt(r2 - dist2);
    float t = proj - decal;
    if (t < 0.0f) {
        t = proj + decal;
    }
    if (t < 0.0f || t > porteeMax) {
        return false;
    }
    outT = t;
    return true;
}

} // namespace

const char *NomArticle(TypeArticle t) {
    switch (t) {
        case TypeArticle::Pomme:   return "pomme";
        case TypeArticle::Mangue:  return "mangue";
        case TypeArticle::Orange:  return "orange";
        case TypeArticle::Tomate:  return "tomate";
        case TypeArticle::Carotte: return "carotte";
        default:                   return "inconnu";
    }
}

int32_t PrixUnitaireFCFA(TypeArticle t) {
    switch (t) {
        case TypeArticle::Pomme:   return 150;
        case TypeArticle::Mangue:  return 250;
        case TypeArticle::Orange:  return 100;
        case TypeArticle::Tomate:  return 75;
        case TypeArticle::Carotte: return 50;
        default:                   return 0;
    }
}

GestionnaireCommandePanier::GestionnaireCommandePanier() {
    DefinirCommande(2, 2, 2, 2, 2);
}

void GestionnaireCommandePanier::DefinirCommande(int32_t pommes, int32_t mangues,
                                                 int32_t oranges, int32_t tomates,
                                                 int32_t carottes) {
    const int32_t q[5] = {pommes, mangues, oranges, tomates, carottes};
    mLignes.clear();
    mLignes.reserve(5);
    for (int i = 0; i < 5; ++i) {
        TypeArticle t = static_cast<TypeArticle>(i);
        mLignes.push_back(LigneCommande{t, q[i] > 0 ? q[i] : 0, 0, PrixUnitaireFCFA(t)});
    }
}

int32_t GestionnaireCommandePanier::DesignerParRayon(const std::vector<InstanceFruit> &instances,
                                                     const Vec3 &origine,
                                                     const Vec3 &direction,
                                                     float porteeMax,
                                                     float &outDistance) const {
    Vec3 dirUnit{};
    if (!Normaliser(direction, dirUnit) || porteeMax <= 0.0f) {
        outDistance = 0.0f;
        return -1;
    }

    float meilleurT = porteeMax + 1.0f;
    int32_t meilleurIdx = -1;
    for (std::size_t i = 0; i < instances.size(); ++i) {
        const InstanceFruit &inst = instances[i];
        if (!inst.active) {
            continue;
        }
        float t = 0.0f;
        if (IntersecterRayonSphere(origine, dirUnit, inst.position, inst.rayon, porteeMax, t)) {
            if (t < meilleurT) {
                meilleurT = t;
                meilleurIdx = static_cast<int32_t>(i);
            }
        }
    }
    outDistance = (meilleurIdx >= 0) ? meilleurT : 0.0f;
    return meilleurIdx;
}

StatutRamassage GestionnaireCommandePanier::Ramasser(std::vector<InstanceFruit> &instances,
                                                     int32_t indexInstance) {
    if (indexInstance < 0 || static_cast<std::size_t>(indexInstance) >= instances.size()) {
        return StatutRamassage::HorsPorteeOuInexistant;
    }
    InstanceFruit &inst = instances[static_cast<std::size_t>(indexInstance)];
    if (!inst.active) {
        return StatutRamassage::DejaRamasse;
    }
    const std::size_t idxArt = static_cast<std::size_t>(inst.article);
    if (idxArt >= mLignes.size() || mLignes[idxArt].Manque() <= 0) {
        return StatutRamassage::NonDemandeOuComplet;
    }
    inst.active = false;
    ++mLignes[idxArt].ramasse;
    return StatutRamassage::Ramasse;
}

int32_t GestionnaireCommandePanier::TotalPanierFCFA() const {
    int32_t total = 0;
    for (const LigneCommande &l : mLignes) {
        total += l.ramasse * l.prixUnitaire;
    }
    return total;
}

int32_t GestionnaireCommandePanier::TotalArticlesRamasses() const {
    int32_t total = 0;
    for (const LigneCommande &l : mLignes) {
        total += l.ramasse;
    }
    return total;
}

int32_t GestionnaireCommandePanier::TotalArticlesManquants() const {
    int32_t total = 0;
    for (const LigneCommande &l : mLignes) {
        total += l.Manque();
    }
    return total;
}

bool GestionnaireCommandePanier::CommandeComplete() const {
    return TotalArticlesManquants() == 0;
}

std::string GestionnaireCommandePanier::ResumeTexte() const {
    std::string out;
    char buf[128];
    for (const LigneCommande &l : mLignes) {
        std::snprintf(buf, sizeof(buf), "%s: %d/%d (manque %d, %d FCFA/u)\n",
                      NomArticle(l.article), l.ramasse, l.demandee, l.Manque(), l.prixUnitaire);
        out += buf;
    }
    std::snprintf(buf, sizeof(buf), "Total panier: %d FCFA | Manquants: %d\n",
                  TotalPanierFCFA(), TotalArticlesManquants());
    out += buf;
    return out;
}

} // namespace marche
