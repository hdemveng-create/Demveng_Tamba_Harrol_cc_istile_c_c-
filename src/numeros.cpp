// numeros.cpp -- EXERCICE 2 : numeros de documents (ex. FAC-2026-0001)
#include "numeros.hpp"

// ---------- Fonctions auxiliaires (utilisees seulement dans ce fichier) ----------
namespace {

// Retourne true si le texte n'est pas vide et ne contient que des chiffres
bool toutChiffres(const std::string& s)
{
    if (s.size() == 0) {
        return false;
    }
    for (std::size_t i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}

// Transforme un texte de chiffres en nombre (on a deja verifie qu'il n'y a que des chiffres)
int versEntier(const std::string& s)
{
    int resultat = 0;
    for (std::size_t i = 0; i < s.size(); i++) {
        resultat = resultat * 10 + (s[i] - '0');
    }
    return resultat;
}

// Verifie que le type est DEV, FAC ou AV
bool typeValide(const std::string& type)
{
    return type == "DEV" || type == "FAC" || type == "AV";
}


std::vector<std::string> decouper(const std::string& texte)
{
    std::vector<std::string> morceaux;
    std::string courant = "";

    for (std::size_t i = 0; i < texte.size(); i++) {
        if (texte[i] == '-') {
            morceaux.push_back(courant);   
            courant = "";                 
        } else {
            courant += texte[i];
        }
    }
    morceaux.push_back(courant);     

    return morceaux;
}

} 



std::string genererNumero(const std::string& type, int annee, int sequence)
{
    // on verifie les trois valeurs
    if (!typeValide(type)) {
        return "";
    }
    if (annee < 2000 || annee > 2999) {
        return "";
    }
    if (sequence < 1 || sequence > 999999) {
        return "";
    }

    // on met des zeros a gauche jusqu'a avoir 4 chiffres
    std::string seq = std::to_string(sequence);
    while (seq.size() < 4) {
        seq = "0" + seq;
    }

    return type + "-" + std::to_string(annee) + "-" + seq;
}



bool analyserNumero(const std::string& texte, std::string& type, int& annee, int& sequence,
                    std::string& erreur)
{
    std::vector<std::string> morceaux = decouper(texte);

    // 1) il faut exactement 3 morceaux
    if (morceaux.size() != 3) {
        erreur = "format invalide";
        return false;
    }

    std::string leType = morceaux[0];
    std::string lAnnee = morceaux[1];
    std::string laSequence = morceaux[2];

    // 2) le type
    if (!typeValide(leType)) {
        erreur = "type inconnu";
        return false;
    }

    // 3) l'annee : 4 chiffres, entre 2000 et 2999
    if (lAnnee.size() != 4 || !toutChiffres(lAnnee)) {
        erreur = "annee invalide";
        return false;
    }
    int valeurAnnee = versEntier(lAnnee);
    if (valeurAnnee < 2000 || valeurAnnee > 2999) {
        erreur = "annee invalide";
        return false;
    }

    // 4) la sequence : que des chiffres, entre 4 et 9 chiffres, valeur d'au moins 1
    if (!toutChiffres(laSequence) || laSequence.size() < 4 || laSequence.size() > 9) {
        erreur = "sequence invalide";
        return false;
    }
    int valeurSequence = versEntier(laSequence);
    if (valeurSequence == 0) {
        erreur = "sequence invalide";
        return false;
    }

    // tout est bon : on peut enfin modifier les parametres
    type = leType;
    annee = valeurAnnee;
    sequence = valeurSequence;
    erreur = "";
    return true;
}



bool sansTrou(const std::vector<std::string>& numeros, std::string& erreur)
{
    std::string typePremier = "";
    int anneePremier = 0;

    for (std::size_t i = 0; i < numeros.size(); i++) {
        std::string t;
        int a = 0;
        int s = 0;
        std::string motif;

        // 1) le numero doit etre valide
        if (!analyserNumero(numeros[i], t, a, s, motif)) {
            erreur = "numero invalide : " + numeros[i] + " (" + motif + ")";
            return false;
        }

        // 2) le premier numero donne le type et l'annee de reference
        if (i == 0) {
            typePremier = t;
            anneePremier = a;
        }

        // 3) les autres doivent avoir le meme type et la meme annee
        if (t != typePremier || a != anneePremier) {
            erreur = "type ou annee different : " + numeros[i];
            return false;
        }

        // 4) la sequence attendue est 1, puis 2, puis 3...
        int attendu = (int)i + 1;
        if (s > attendu) {
            erreur = "trou avant : " + numeros[i];
            return false;
        }
        if (s < attendu) {
            erreur = "doublon ou desordre : " + numeros[i];
            return false;
        }
    }

    erreur = "";
    return true;
}