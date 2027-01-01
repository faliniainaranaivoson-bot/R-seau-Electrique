#include "simulation/hpp/Report.hpp"

#include <fstream>
#include <stdexcept>

namespace pg
{
    void Report::enregistrer(int t, ligne_csv ligne)
    {
        ligne.t = t;
        lignes.push_back(ligne);
    }

    void Report::reset() { lignes = DynamicArray<ligne_csv>(); }

    void Report::ecrireCSV(const std::string &chemin) const
    {
        std::ofstream f(chemin);
        if (!f)
            throw std::runtime_error("Impossible d'ecrire " + chemin);

        f << "heure;solaire_MW;eolien_MW;gaz_MW;charbon_MW;demande_MW;servie_MW;"
             "delestee_MW;energie_delestee_MWh;ecretee_MW;energie_ecretee_MWh;"
             "stock_MWh;excedent_MW;cout_EUR;co2_t;lignes_surchargees\n";

        const Duration dt(1.0); // un pas = 1 h
        for (const ligne_csv &l : lignes)
        {
            f << l.t << ';' << l.solaire << ';' << l.eolien << ';'
              << l.gaz << ';' << l.charbon << ';'
              << l.demande << ';' << l.servie << ';'
              << l.delestee << ';' << l.delestee * dt << ';'
              << l.ecretee << ';' << l.ecretee * dt << ';'
              << l.stock << ';' << l.excedent << ';'
              << l.cout << ';' << l.co2 << ';' << l.surchargees << '\n';
        }
    }

    void Report::afficherResume(std::ostream &os) const
    {
        const Duration dt(1.0);
        Energy solaire, eolien, gaz, charbon, ecretee, nonFournie, excedent;
        double cout = 0, co2 = 0;
        int heuresSurcharge = 0;

        for (const ligne_csv &l : lignes)
        {
            solaire += l.solaire * dt; // Power * Duration = Energy
            eolien += l.eolien * dt;
            gaz += l.gaz * dt;
            charbon += l.charbon * dt;
            ecretee += l.ecretee * dt;
            nonFournie += l.delestee * dt;
            excedent += l.excedent * dt;
            cout += l.cout;
            co2 += l.co2;
            if (l.surchargees > 0)
                ++heuresSurcharge;
        }

        double renouvelable = (solaire + eolien).getValue();
        double total = renouvelable + (gaz + charbon).getValue();
        double part = total > 0 ? 100.0 * renouvelable / total : 0.0; // pas de division par 0

        os 
           << "Energie solaire : " << solaire << " MWh\n"
           << "Energie eolienne : " << eolien << " MWh\n"
           << "Energie gaz : " << gaz << " MWh\n"
           << "Energie charbon : " << charbon << " MWh\n"
           << "Energie ecretee : " << ecretee << " MWh\n"
           << "Energie non fournie : " << nonFournie << " MWh\n"
           << "Cout total : " << cout << " EUR\n"
           << "Emissions totales : " << co2 << " t de CO2\n"
           << "Part renouvelable : " << part << " %\n"
           << "Heures avec surcharge : " << heuresSurcharge << "\n"
           << "Energie excedentaire dissipee : " << excedent << " MWh\n";
    }
}