#include "test/meteo.hpp"
#include "simulation/hpp/Scenario.hpp"

// =================================================================
//  SCÉNARIO DE TEST
// =================================================================
// Scenario::n et Scenario::v sont déclarées mais pas encore codées. On en donne
// ici une version simplifiée, qui renvoie la météo choisie par le test.
// À SUPPRIMER quand elles seront codées dans Scenario.cpp, sinon l'édition de
// liens signalera une double définition.
float nuagesTest = 0.0f; // couverture nuageuse, entre 0 et 1
float ventTest = 0.0f;   // vitesse du vent en m/s

float pg::Scenario::n(int) const { return nuagesTest; }
float pg::Scenario::v(int) const { return ventTest; }
