#include <iostream>
#include <stdexcept>
#include "commun/hpp/Quantity.hpp"
#include "test/outils.hpp"

using pg::Duration;
using pg::Energy;
using pg::Power;

// Renvoie true si multiplier ou diviser 10 MW par un facteur négatif lance une
// exception. Sans le catch, elle arrêterait tout le programme.
static bool facteurNegatifRefuse(bool division)
{
    Power p(10.0);
    try
    {
        if (division)
            p /= -2.0;
        else
            p *= -2.0;
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "exception recue : " << e.what() << '\n';
        return true;
    }
    return false;
}

// =================================================================
//  TEST DE QUANTITY
// =================================================================
void testQuantity()
{
    const Power zero;
    const Power a(30.0);
    const Power b(20.0);

    verifier(zero == Power(0.0), "constructeur par defaut");

    verifier(a + b == Power(50.0), "a + b");
    verifier(a - b == Power(10.0), "a - b");
    verifier(a * 2.0 == Power(60.0), "a * 2");
    verifier(a / 2.0 == Power(15.0), "a / 2");
    verifier(a == Power(30.0), "a non modifie");

    Power c(10.0);
    c += a;
    verifier(c == Power(40.0), "+=");
    c -= b;
    verifier(c == Power(20.0), "-=");
    c *= 3.0;
    verifier(c == Power(60.0), "*=");
    c /= 4.0;
    verifier(c == Power(15.0), "/=");

    verifier(a != b, "!=");
    verifier(b < a, "<");
    verifier(a > b, ">");
    verifier(a <= a, "<=");
    verifier(a >= b, ">=");

    const Duration dt(2.0);
    const Energy e = a * dt;
    verifier(e == Energy(60.0), "Power * Duration = Energy");

    std::cout << "Affichage : " << a << " MW, " << e << " MWh\n";

    // Un facteur négatif donnerait une quantité négative : il est refusé.
    verifier(facteurNegatifRefuse(false), "*= -2 refuse");
    verifier(facteurNegatifRefuse(true), "/= -2 refuse");

    // La division par 0 donne 0 avec un message, pour / comme pour /=.
    Power d(10.0);
    d /= 0.0;
    verifier(d == Power(0.0), "10 /= 0 vaut 0");
    verifier(Power(10.0) / 0.0 == Power(0.0), "10 / 0 vaut 0");

    // Chaque ligne doit REFUSER de compiler : decommente-les une par une.
    // Power p = 50.0;
    // auto x = a + e;
    // bool y = (a < e);
    // auto z = a * b;
}
