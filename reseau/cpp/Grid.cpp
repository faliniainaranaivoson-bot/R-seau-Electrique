#include "reseau/hpp/Grid.hpp"
#include <stdexcept>
#include <utility>
#include "noeuds/hpp/Jonction.hpp"
#include "noeuds/hpp/Node.hpp"

namespace pg
{
    void Grid::addNode(std::unique_ptr<Node> noeud){
        if(!noeud){
            throw std::runtime_error("Noeud vide");
        }
        if(trouver(noeud->getNom()) != nullptr){
            throw std::runtime_error("Nom du noeud en double :" + noeud->getNom());
        }
        if(racine == nullptr && dynamic_cast<Jonction *>(noeud.get()) != nullptr){
            racine = noeud.get();
        }
        noeuds.push_back(std::move(noeud));
    }

    void Grid::addLine(const std::string &nom, const std::string &n1, const std::string &n2, Power capacite){
        Node* a= trouver(n1);
        Node* b= trouver(n2);
        if(a == nullptr || b == nullptr){
            throw std::runtime_error("Ligne" + nom + " : noeud inconnu");
        }
        lignes.push_back(std::make_unique<Line>(nom, a, b, capacite));
    }

    Node* Grid::trouver(const std::string &nom) const{
        for(const auto &n : noeuds){
            if(n->getNom()==nom){
                return n.get();
            }
        }
        return nullptr;
    }

    Node* Grid::getRacine()const{
        return racine;

    }

    int Grid::nbNoeuds()const{
        return noeuds.taille();
    }

    int Grid::nbLignes() const{
        return lignes.taille();
    }

    Node& Grid::noeud(int i){
        return *noeuds[i];
    }

    Line& Grid::ligne(int i){
        return *lignes[i];
    }

    double Grid::parcourir(Node *noeud, const Line *venue, DynamicArray<Node *> &vus){
        for (Node *deja : vus)
            if (deja == noeud)
                throw std::runtime_error("Cycle détecté au nœud " + noeud->getNom());
        vus.push_back(noeud);
 
        double somme = noeud->injectionNette();
        for (auto &l : lignes)
        {
            if (l.get() == venue) // ne pas remonter par où on est arrivé
                continue;
 
            Node *voisin = nullptr;
            if (l->getN1() == noeud)
                voisin = l->getN2();
            else if (l->getN2() == noeud)
                voisin = l->getN1();
            else
                continue;
 
            double sousTotal = parcourir(voisin, l.get(), vus);
            l->setFlux(sousTotal);
            somme += sousTotal;
        }
        return somme;
    }


    void Grid::calculerFlux(){
        if(racine == nullptr){
            throw std::runtime_error("Le réseau n'a aucune jonction");
        }

        DynamicArray<Node *> vus;
        parcourir(racine, nullptr, vus);

        if(vus.taille() != noeuds.taille()){
            throw std::runtime_error("Des nœuds ne sont pas reliés à la racine");
        }
    }
}
