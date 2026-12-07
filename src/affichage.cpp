// affichage.cpp -- EXERCICE 5 : A COMPLETER (lire affichage.hpp, qui contient les specifications)
#include "affichage.hpp"

#include "devis.hpp"   // validerLigne (exercice 4) sera utile a lireDevis

bool lireEntier(const std::string& texte, std::int64_t& v)
{
    // TODO : attention, std::stoll accepte des espaces au debut et un '+' : verifiez vous-meme la syntaxe.
    (void)texte; (void)v;
    return false;
}

std::string formaterMontant(Montant m)
{
    // TODO
    (void)m;
    return "";
}

std::string aDroite(const std::string& s, std::size_t largeur)
{
    // TODO
    (void)largeur;
    return s;
}

std::string aGauche(const std::string& s, std::size_t largeur)
{
    // TODO
    (void)largeur;
    return s;
}

std::string afficherTotaux(const Totaux& t, bool exonere)
{
   
    (void)t; (void)exonere;
    return "";
}

bool lireDevis(std::istream& in, Devis& d, std::vector<std::string>& erreurs)
{

    (void)in;
    d = Devis();
    erreurs.clear();
    erreurs.push_back("A FAIRE");
    return false;
}
