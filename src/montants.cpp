// montants.cpp -- EXERCICE 1 : calcul exact des montants
#include "montants.hpp"

#include <limits>   // pour avoir le plus grand int64_t

// Calcule quantite x personnes x prixUnitaire en verifiant les erreurs
bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant& resultat, std::string& erreur)
{

    if (quantite <= 0) {
        erreur = "quantite invalide";
        return false;
    }
    if (personnes <= 0) {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (prixUnitaire <= 0) {
        erreur = "prix unitaire invalide";
        return false;
    }


    const std::int64_t MAX = std::numeric_limits<std::int64_t>::max();

    if (quantite > MAX / personnes) {
        erreur = "depassement de capacite";
        return false;
    }
    std::int64_t produit = quantite * personnes;

    if (produit > MAX / prixUnitaire) {
        erreur = "depassement de capacite";
        return false;
    }

    resultat = produit * prixUnitaire;
    erreur = "";
    return true;
}


Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    return (base * tauxCentiemes + 5000) / 10000;
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    return appliquerTaux(htBrut, remiseCentiemes);
}


Montant montantTVA(Montant htNet, bool exonere)
{
    if (exonere) {
        return 0;
    }
    return appliquerTaux(htNet, TAUX_TVA_CENTIEMES);
}