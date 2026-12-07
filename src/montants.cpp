// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"
#include <stdexcept> // std::invalid_argument

#include <limits> // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t

bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire, Montant &resultat, std::string &erreur)
{
    if (quantite <= 0)
    {
        erreur = "quantite invalide";
        return false;
    }
    if (personnes <= 0)
    {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (prixUnitaire <= 0)
    {
        erreur = "prix unitaire invalide";
        return false;
    }
    const Montant maximum = std::numeric_limits<Montant>::max();
    if (quantite > maximum / personnes)
    {
        erreur = "depassement de capacite";
        return false;
    }

    const Montant quantiteTotale = quantite * personnes;
    if (quantiteTotale > maximum / prixUnitaire)
    {
        erreur = "depassement de capacite";
        return false;
    }

    resultat = quantiteTotale * prixUnitaire;
    return true;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    if (base < 0 || base > 1000000000000)
    {
        throw std::invalid_argument("base invalide");
    }
    if (tauxCentiemes < 0 || tauxCentiemes > 10000)
    {
        throw std::invalid_argument("taux invalide");
    }

    const Montant produit = base * tauxCentiemes;
    const Montant quotient = produit / 10000;
    const Montant reste = produit % 10000;
    return quotient + (reste >= 5000 ? 1 : 0);
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    return appliquerTaux(htBrut, remiseCentiemes);
}
Montant montantTVA(Montant htNet, bool exonere)
{
    return exonere ? 0 : appliquerTaux(htNet, TAUX_TVA_CENTIEMES);
}
