using System;
using System.Collections.Generic;
using System.Text;
using UnityEngine;

public enum TypeArticleMarche
{
    Pomme = 0,
    Mangue = 1,
    Orange = 2,
    Tomate = 3,
    Carotte = 4
}

[Serializable]
public class LigneCommandeMarche
{
    public TypeArticleMarche article;
    public int demandee;
    public int ramasse;
    public int prixUnitaireFCFA;

    public int Manque => Math.Max(0, demandee - ramasse);
}

/// <summary>
/// Porte la commande du jour et le panier (quantites, prix, manque par article).
/// </summary>
public class Commandes : MonoBehaviour
{
    [SerializeField] private List<LigneCommandeMarche> lignes = new List<LigneCommandeMarche>();

    private void Awake()
    {
        if (lignes.Count == 0)
        {
            ReinitialiserCommandeParDefaut();
        }
    }

    public void ReinitialiserCommandeParDefaut()
    {
        lignes = new List<LigneCommandeMarche>
        {
            new LigneCommandeMarche { article = TypeArticleMarche.Pomme,   demandee = 2, ramasse = 0, prixUnitaireFCFA = 150 },
            new LigneCommandeMarche { article = TypeArticleMarche.Mangue,  demandee = 2, ramasse = 0, prixUnitaireFCFA = 250 },
            new LigneCommandeMarche { article = TypeArticleMarche.Orange,  demandee = 2, ramasse = 0, prixUnitaireFCFA = 100 },
            new LigneCommandeMarche { article = TypeArticleMarche.Tomate,  demandee = 2, ramasse = 0, prixUnitaireFCFA = 75 },
            new LigneCommandeMarche { article = TypeArticleMarche.Carotte, demandee = 2, ramasse = 0, prixUnitaireFCFA = 50 },
        };
    }

    public bool EssayerAjouterAuPanier(TypeArticleMarche article)
    {
        foreach (var l in lignes)
        {
            if (l.article == article)
            {
                if (l.Manque <= 0)
                {
                    return false;
                }
                l.ramasse += 1;
                return true;
            }
        }
        return false;
    }

    public int TotalFCFA()
    {
        int total = 0;
        foreach (var l in lignes)
        {
            total += l.ramasse * l.prixUnitaireFCFA;
        }
        return total;
    }

    public int TotalManquants()
    {
        int total = 0;
        foreach (var l in lignes)
        {
            total += l.Manque;
        }
        return total;
    }

    public string ConstruireResume()
    {
        var sb = new StringBuilder();
        foreach (var l in lignes)
        {
            sb.AppendLine($"{l.article} : {l.ramasse}/{l.demandee} (manque {l.Manque}, {l.prixUnitaireFCFA} FCFA)");
        }
        sb.Append($"Total : {TotalFCFA()} FCFA | Manquants : {TotalManquants()}");
        return sb.ToString();
    }
}
