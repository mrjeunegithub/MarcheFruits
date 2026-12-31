using System.Collections.Generic;
using UnityEngine;

/// <summary>
/// Identifie un fruit ramassable sur un etal du marche couvert.
/// </summary>
public class ArticleEtal : MonoBehaviour
{
    public TypeArticleMarche article = TypeArticleMarche.Pomme;
    public bool ramasse = false;
}

/// <summary>
/// Gere la liste des instances presentes sur les etals et leur retrait sans recharger la scene.
/// </summary>
public class Marche : MonoBehaviour
{
    [SerializeField] private List<ArticleEtal> instances = new List<ArticleEtal>();

    private void Awake()
    {
        if (instances.Count == 0)
        {
            instances.AddRange(FindObjectsByType<ArticleEtal>(FindObjectsSortMode.None));
        }
    }

    public int NbInstancesActives()
    {
        int count = 0;
        foreach (var inst in instances)
        {
            if (inst != null && !inst.ramasse && inst.gameObject.activeSelf)
            {
                count += 1;
            }
        }
        return count;
    }

    public bool RetirerInstance(ArticleEtal cible)
    {
        if (cible == null || cible.ramasse)
        {
            return false;
        }
        cible.ramasse = true;
        cible.gameObject.SetActive(false);
        return true;
    }
}
