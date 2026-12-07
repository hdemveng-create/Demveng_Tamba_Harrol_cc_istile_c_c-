// lettres.cpp -- EXERCICE 3 : montant en lettres
#include "lettres.hpp"

namespace {

// Tables fournies
const char* const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
const char* const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};


std::string sousCent(int n, bool final)
{
    // de 1 a 19 : on prend directement dans le tableau
    if (n < 20) {
        return UNITES[n];
    }

    int dizaine = n / 10;  
    int unite = n % 10;   


    if (dizaine >= 2 && dizaine <= 6) {
        std::string debut = DIZAINES[dizaine];
        if (unite == 0) {
            return debut;
        }
        if (unite == 1) {
            return debut + " et un";       
        }
        return debut + "-" + UNITES[unite];    
    }


    if (dizaine == 7) {
        if (unite == 1) {
            return "soixante et onze";
        }
        return std::string("soixante-") + UNITES[10 + unite];
    }


    if (dizaine == 8) {
        if (unite == 0) {
            if (final) {
                return "quatre-vingts";    
            }
            return "quatre-vingt";
        }
        return std::string("quatre-vingt-") + UNITES[unite];
    }


    return std::string("quatre-vingt-") + UNITES[10 + unite];
}


std::string sousMille(int n, bool final)
{
    int centaines = n / 100;   // ex : pour 456, centaines = 4
    int reste = n % 100;       // ex : pour 456, reste = 56

    // moins de 100 : on utilise sousCent
    if (centaines == 0) {
        return sousCent(reste, final);
    }

    // la partie "cent"
    std::string texte;
    if (centaines == 1) {
        texte = "cent";                       
    } else {
        texte = std::string(UNITES[centaines]) + " cent";
    }

    if (reste == 0) {
        if (centaines > 1 && final) {
            texte += "s";
        }
        return texte;
    }

    return texte + " " + sousCent(reste, final);
}

} 



std::string enLettres(std::int64_t n)
{
    if (n < 0) {
        return "";
    }
    if (n > 999999999) {
        return "";   
    }
    if (n == 0) {
        return "zero";
    }

    // on separe le nombre en 3 groupes : millions, milliers, reste
    int millions = (int)(n / 1000000);
    int milliers = (int)((n % 1000000) / 1000);
    int reste = (int)(n % 1000);

    std::string texte = "";

    // groupe des millions (bonus)
    if (millions > 0) {
        // "million" est un nom : "quatre-vingts millions", "deux cents millions"
        texte += sousMille(millions, true);
        if (millions == 1) {
            texte += " million";
        } else {
            texte += " millions";
        }
    }

    // groupe des milliers
    if (milliers > 0) {
        if (texte != "") {
            texte += " ";
        }
        if (milliers == 1) {
            texte += "mille";                       
        } else {
            texte += sousMille(milliers, false) + " mille";
        }
    }

    // groupe du reste (de 1 a 999)
    if (reste > 0) {
        if (texte != "") {
            texte += " ";
        }
        texte += sousMille(reste, true);
    }

    return texte;
}



std::string montantEnLettres(Montant n)
{
    if (n < 0) {
        return "";
    }

    std::string texte = enLettres(n);
    if (texte == "") {
        return ""; 
    }

    // singulier pour 0 et 1
    if (n == 0 || n == 1) {
        return texte + " franc CFA";
    }

    // nombre rond de millions : "deux millions de francs CFA"
    if (n >= 1000000 && n % 1000000 == 0) {
        return texte + " de francs CFA";
    }

    return texte + " francs CFA";
}