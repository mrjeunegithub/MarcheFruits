using UnityEngine;

/// <summary>
/// Visee par rayon, designation et ramassage des articles demandes par la commande du jour (S5).
/// </summary>
public class Joueur : MonoBehaviour
{
    [SerializeField] private Camera cameraJoueur;
    [SerializeField] private Marche marche;
    [SerializeField] private Commandes commandes;
    [SerializeField] private float porteeMax = 3.5f;
    [SerializeField] private KeyCode toucheRamasser = KeyCode.E;

    private ArticleEtal articleVise;
    private string messageRetour = "";
    private float tempsMessage;

    private void Awake()
    {
        if (cameraJoueur == null) cameraJoueur = Camera.main;
        if (marche == null) marche = FindFirstObjectByType<Marche>();
        if (commandes == null) commandes = FindFirstObjectByType<Commandes>();
    }

    private void Update()
    {
        MettreAJourVisee();

        if (tempsMessage > 0f)
        {
            tempsMessage -= Time.deltaTime;
            if (tempsMessage <= 0f) messageRetour = "";
        }

        if (articleVise != null && (Input.GetKeyDown(toucheRamasser) || Input.GetMouseButtonDown(0)))
        {
            TenterRamassage(articleVise);
        }
    }

    private void MettreAJourVisee()
    {
        articleVise = null;
        if (cameraJoueur == null) return;

        Ray rayon = cameraJoueur.ViewportPointToRay(new Vector3(0.5f, 0.5f, 0f));
        if (Physics.Raycast(rayon, out RaycastHit impact, porteeMax))
        {
            var art = impact.collider.GetComponentInParent<ArticleEtal>();
            if (art != null && !art.ramasse)
            {
                articleVise = art;
            }
        }
    }

    private void TenterRamassage(ArticleEtal cible)
    {
        if (marche == null || commandes == null) return;

        if (commandes.EssayerAjouterAuPanier(cible.article))
        {
            marche.RetirerInstance(cible);
            messageRetour = $"Ramasse : {cible.article}";
        }
        else
        {
            messageRetour = $"Deja complet ou non demande : {cible.article}";
        }
        tempsMessage = 2.0f;
    }

    private void OnGUI()
    {
        if (commandes != null)
        {
            GUI.Box(new Rect(12, 12, 290, 130), "Panier / Commande");
            GUI.Label(new Rect(22, 34, 270, 100), commandes.ConstruireResume());
        }

        if (articleVise != null)
        {
            GUI.Label(new Rect(Screen.width * 0.5f - 110, Screen.height * 0.5f + 22, 220, 26),
                      $"[E / Clic] Ramasser {articleVise.article}");
        }

        if (!string.IsNullOrEmpty(messageRetour))
        {
            GUI.Label(new Rect(12, 150, 320, 26), messageRetour);
        }
    }
}
