#pragma once

namespace pg
{
    class DispatchStrategy;
    class Grid;
    class Report;
    class Scenario;
    class SheddingPolicy;

    // TODO: à préciser - constructeur absent de l'UML, indispensable pour les attributs références
    class Simulation
    {
    private:
        Grid& grid;
        Scenario& scenario;
        DispatchStrategy* dispatch;
        SheddingPolicy* shedding;
        Report& report;
        int t;

    public:
        void reset();
        void step();
        void run(int nb_pas = 168);
        void changerStrategie(DispatchStrategy* strategie);
    };
}
