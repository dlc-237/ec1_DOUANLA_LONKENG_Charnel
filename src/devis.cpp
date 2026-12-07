// devis.cpp -- EXERCICE 4 : A COMPLETER (lire devis.hpp, qui contient les specifications)
#include "devis.hpp"

#include <algorithm>
#include <limits>
#include <utility>

#include "montants.hpp" // montantLigne, montantRemise, montantTVA (exercice 1)

bool validerLigne(const Ligne &l, std::string &erreur)
{
    if (l.designation.empty())
    {
        erreur = "La designation est  vide";
        return false;
    }
    if (std::find(UNITES_AUTORISEES.begin(), UNITES_AUTORISEES.end(), l.unite) == UNITES_AUTORISEES.end())
    {
        erreur = "unite inconnue : " + l.unite;
        return false;
    }
    if (l.quantite <= 0)
    {
        erreur = "La quantite est invalide";
        return false;
    }
    if (l.personnes <= 0)
    {
        erreur = "Le nombre de personnes est invalide";
        return false;
    }
    if (l.prixUnitaire <= 0)
    {
        erreur = "Le prix unitaire est invalide";
        return false;
    }
    if (l.genre == Genre::Fourniture && l.personnes != 1)
    {
        erreur = "Le nombre de personnes doit valoir 1 pour une fourniture";
        return false;
    }
    if (l.genre == Genre::MainOeuvre && l.unite != "j" && l.unite != "h")
    {
        erreur = "L'unité de main-d'oeuvre doit être 'j' ou 'h'";
        return false;
    }
    return true;
}

bool sousTotal(const Section &s, Montant &resultat, std::string &erreur)
{
    Montant somme = 0;
    for (std::size_t i = 0; i < s.lignes.size(); ++i)
    {
        const Ligne &l = s.lignes[i];
        std::string motif;
        if (!validerLigne(l, motif))
        {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        Montant montant = 0;
        if (!montantLigne(l.quantite, l.personnes, l.prixUnitaire, montant, motif))
        {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }
        if (montant > std::numeric_limits<Montant>::max() - somme)
        {
            erreur = "depassement de capacite";
            return false;
        }
        somme += montant;
    }

    resultat = somme;
    erreur.clear();
    return true;
}

bool calculerDevis(const Devis &d, Totaux &totaux, std::vector<Montant> &sousTotaux,
                   std::string &erreur)
{
    if (d.sections.empty())
    {
        erreur = "devis vide";
        return false;
    }
    if (d.remiseCentiemes < 0 || d.remiseCentiemes > TAUX_MAX_CENTIEMES)
    {
        erreur = "remise invalide";
        return false;
    }

    std::vector<Montant> nouveauxSousTotaux;
    Montant htBrut = 0;
    for (std::size_t i = 0; i < d.sections.size(); ++i)
    {
        Montant sousTotalSection = 0;
        std::string motif;
        if (!sousTotal(d.sections[i], sousTotalSection, motif))
        {
            erreur = "section " + std::to_string(i + 1) + " : " + motif;
            return false;
        }
        if (sousTotalSection > std::numeric_limits<Montant>::max() - htBrut)
        {
            erreur = "depassement de capacite";
            return false;
        }
        htBrut += sousTotalSection;
        nouveauxSousTotaux.push_back(sousTotalSection);
    }

    if (htBrut == 0)
    {
        erreur = "devis vide";
        return false;
    }
    if (htBrut > 1000000000000LL)
    {
        erreur = "depassement de capacite";
        return false;
    }

    const Montant remise = montantRemise(htBrut, d.remiseCentiemes);
    const Montant htNet = htBrut - remise;
    const Montant tva = montantTVA(htNet, d.exonere);
    const Totaux nouveauxTotaux{htBrut, remise, htNet, tva, htNet + tva};

    sousTotaux = std::move(nouveauxSousTotaux);
    totaux = nouveauxTotaux;
    erreur.clear();
    return true;
}

const Ligne *ligneLaPlusChere(const Section &s)
{
    if (s.lignes.empty())
    {
        return nullptr;
    }

    const Ligne *plusChere = &s.lignes[0];
    for (std::size_t i = 1; i < s.lignes.size(); ++i)
    {
        if (montantBrut(s.lignes[i]) > montantBrut(*plusChere))
        {
            plusChere = &s.lignes[i];
        }
    }
    return plusChere;
}

void trierParMontantDecroissant(Section &s)
{
    std::stable_sort(s.lignes.begin(), s.lignes.end(), [](const Ligne &a, const Ligne &b)
                     { return montantBrut(a) > montantBrut(b); });
}
