#include "simulation/hpp/Scenario.hpp"
#include <fstream>
#include <string>
#include <stdexcept>
#include <sstream>

namespace pg
{
    float Scenario::n(int t) const{
        return nuages[t];
    }

    float Scenario::v(int t) const{
        return vents[t];
    }

    void Scenario::load(const std::string &chemin){
        std::ifstream fichier(chemin);
        if(!fichier){
            throw std::runtime_error("Impossible d'ouvrir" + chemin); 
        }
        DynamicArray<float> nouveauxNuages;
        DynamicArray<float> nouveauxVents;

        std::string ligne;
        std::getline(fichier, ligne);

        while(std::getline(fichier, ligne)){
            if(ligne.empty() || ligne == "\r"){
                continue;
            }
            std::stringstream flux(ligne);
            int heure = 0;
            float nuage = 0, vent = 0;
            char sep1 = 0, sep2 = 0;

            bool lu = static_cast<bool>(flux >> heure >> sep1 >> nuage >> sep2 >> vent);
            flux >> std::ws; // ignore les espaces et le \r 

            if (!lu || sep1 != ';' || sep2 != ';' || !flux.eof()){
                throw std::runtime_error("Ligne illisible dans " + chemin + " : " + ligne);
            }
                
            if (heure != nouveauxNuages.taille()){
                throw std::runtime_error("Heure inattendue dans " + chemin + " : " + ligne);
            }

            if (nuage < 0 || nuage > 1 || vent < 0){
                throw std::runtime_error("Valeur impossible dans " + chemin + " : " + ligne);
            }

            nouveauxNuages.push_back(nuage);
            nouveauxVents.push_back(vent);
        }
            
        if (nouveauxNuages.taille() != NB_PAS){
            throw std::runtime_error(chemin + " doit contenir 168 pas de temps");
        }
           
        nuages = std::move(nouveauxNuages);
        vents = std::move(nouveauxVents);
        
    }

}
