// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"

namespace
{

    // Tables fournies (inutile de les retaper).
    const char *const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                    "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                    "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
    const char *const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

    std::string sousCent(int n, bool final)
    {
        if (n < 20)
        {
            return UNITES[n];
        }
        if (n < 70)
        {
            const int dizaine = n / 10;
            const int unite = n % 10;
            if (unite == 0)
            {
                return DIZAINES[dizaine];
            }
            if (unite == 1)
            {
                return std::string(DIZAINES[dizaine]) + " et un";
            }
            return std::string(DIZAINES[dizaine]) + "-" + UNITES[unite];
        }
        if (n < 80)
        {
            return n == 71 ? "soixante et onze" : "soixante-" + std::string(UNITES[n - 60]);
        }
        if (n == 80)
        {
            return final ? "quatre-vingts" : "quatre-vingt";
        }
        return "quatre-vingt-" + sousCent(n - 80, false);
    }

    std::string sousMille(int n, bool final)
    {
        const int centaines = n / 100;
        const int reste = n % 100;
        if (centaines == 0)
        {
            return sousCent(n, final);
        }

        std::string resultat = centaines == 1 ? "cent" : std::string(UNITES[centaines]) + " cent";
        if (centaines > 1 && reste == 0 && final)
        {
            resultat += "s";
        }
        if (reste != 0)
        {
            resultat += " " + sousCent(reste, final);
        }
        return resultat;
    }

}

std::string enLettres(std::int64_t n)
{
    if (n < 0)
    {
        return "nombre négatif";
    }
    if (n == 0)
    {
        return "zero";
    }
    if (n > 999999999)
    {
        return "trop grand";
    }
    if (n < 1000)
    {
        return sousMille(static_cast<int>(n), true);
    }

    if (n < 1000000)
    {
        const int milliers = static_cast<int>(n / 1000);
        const int reste = static_cast<int>(n % 1000);
        std::string resultat = milliers == 1 ? "mille" : sousMille(milliers, false) + " mille";
        if (reste != 0)
        {
            resultat += " " + sousMille(reste, true);
        }
        return resultat;
    }

    const int millions = static_cast<int>(n / 1000000);
    const int reste = static_cast<int>(n % 1000000);
    std::string resultat = sousMille(millions, true) + (millions == 1 ? " million" : " millions");
    if (reste != 0)
    {
        resultat += " " + enLettres(reste);
    }
    return resultat;
}

std::string montantEnLettres(Montant n)
{
    if (n < 0)
    {
        return "";
    }
    if (n < 1000000)
    {
        return enLettres(n) + " franc CFA" + (n == 0 || n == 1 ? "" : "s");
    }
    const std::string liaison = n % 1000000 == 0 ? " de" : "";
    return enLettres(n) + liaison + " franc CFA" + (n == 1 ? "" : "s");
}
