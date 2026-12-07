// devis.cpp -- EXERCICE 4 : calcul d'un devis
#include "devis.hpp"

#include <limits>         // pour le plus grand int64_t

#include "montants.hpp"   // montantLigne, montantRemise, montantTVA (exercice 1)


bool validerLigne(const Ligne& l, std::string& erreur)
{

    if (l.designation == "") {
        erreur = "designation vide";
        return false;
    }


    bool uniteTrouvee = false;
    for (std::size_t i = 0; i < UNITES_AUTORISEES.size(); i++) {
        if (UNITES_AUTORISEES[i] == l.unite) {
            uniteTrouvee = true;
        }
    }
    if (!uniteTrouvee) {
        erreur = "unite inconnue : " + l.unite;
        return false;
    }


    if (l.quantite <= 0) {
        erreur = "quantite invalide";
        return false;
    }
    if (l.personnes <= 0) {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (l.prixUnitaire <= 0) {
        erreur = "prix unitaire invalide";
        return false;
    }


    if (l.genre == Genre::Fourniture && l.personnes != 1) {
        erreur = "personnes doit valoir 1 pour une fourniture";
        return false;
    }


    if (l.genre == Genre::MainOeuvre && l.unite != "j" && l.unite != "h") {
        erreur = "unite de main-d'oeuvre : j ou h";
        return false;
    }

    erreur = "";
    return true;
}


bool sousTotal(const Section& s, Montant& resultat, std::string& erreur)
{
    const Montant MAX = std::numeric_limits<Montant>::max();
    Montant total = 0;   

    for (std::size_t i = 0; i < s.lignes.size(); i++) {
        const Ligne& l = s.lignes[i];
        std::string motif;
        int numero = (int)i + 1;    


        if (!validerLigne(l, motif)) {
            erreur = "ligne " + std::to_string(numero) + " : " + motif;
            return false;
        }

        Montant montant = 0;
        if (!montantLigne(l.quantite, l.personnes, l.prixUnitaire, montant, motif)) {
            erreur = "ligne " + std::to_string(numero) + " : " + motif;
            return false;
        }
        if (total > MAX - montant) {
            erreur = "depassement de capacite";
            return false;
        }
        total = total + montant;
    }

    resultat = total;
    erreur = "";
    return true;
}


bool calculerDevis(const Devis& d, Totaux& totaux, std::vector<Montant>& sousTotaux,
                   std::string& erreur)
{
    const Montant MAX = std::numeric_limits<Montant>::max();

    if (d.sections.size() == 0) {
        erreur = "devis vide";
        return false;
    }


    if (d.remiseCentiemes < 0 || d.remiseCentiemes > TAUX_MAX_CENTIEMES) {
        erreur = "remise invalide";
        return false;
    }


    std::vector<Montant> lesSousTotaux;
    Montant htBrut = 0;

    for (std::size_t i = 0; i < d.sections.size(); i++) {
        Montant st = 0;
        std::string motif;

        if (!sousTotal(d.sections[i], st, motif)) {
            erreur = "section " + std::to_string(i + 1) + " : " + motif;
            return false;
        }
        if (htBrut > MAX - st) {
            erreur = "depassement de capacite";
            return false;
        }
        htBrut = htBrut + st;
        lesSousTotaux.push_back(st);
    }


    if (htBrut == 0) {
        erreur = "devis vide";
        return false;
    }


    if (htBrut > 1000000000000LL) {
        erreur = "depassement de capacite";
        return false;
    }

    Montant remise = montantRemise(htBrut, d.remiseCentiemes);
    Montant htNet = htBrut - remise;
    Montant tva = montantTVA(htNet, d.exonere);
    Montant ttc = htNet + tva;

    totaux.htBrut = htBrut;
    totaux.remise = remise;
    totaux.htNet = htNet;
    totaux.tva = tva;
    totaux.ttc = ttc;
    sousTotaux = lesSousTotaux;
    erreur = "";
    return true;
}


const Ligne* ligneLaPlusChere(const Section& s)
{
    if (s.lignes.size() == 0) {
        return nullptr;     
    }

    std::size_t idmax = 0;   
    for (std::size_t i = 1; i < s.lignes.size(); i++) {

        if (montantBrut(s.lignes[i]) > montantBrut(s.lignes[idmax])) {
            idmax = i;
        }
    }

    return &s.lignes[idmax];
}



void trierParMontantDecroissant(Section& s)
{
    int n = (int)s.lignes.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (montantBrut(s.lignes[j]) < montantBrut(s.lignes[j + 1])) {
                Ligne temp = s.lignes[j];
                s.lignes[j] = s.lignes[j + 1];
                s.lignes[j + 1] = temp;
            }
        }
    }
}