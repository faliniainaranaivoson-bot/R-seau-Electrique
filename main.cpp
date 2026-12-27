#include <iostream>
#include "commun/hpp/Quantity.hpp"

using pg::Duration;
using pg::Energy;
using pg::Power;

int echecs = 0; // toléré dans ce test jetable, pas dans le simulateur

void verifier(bool condition, const char *nom)
{
    std::cout << (condition ? "[OK]    " : "[ECHEC] ") << nom << '\n';
    if (!condition)
        ++echecs;
}

int main()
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

    // Chaque ligne doit REFUSER de compiler : decommente-les une par une.
    // Power p = 50.0;
    // auto x = a + e;
    // bool y = (a < e);
    // auto z = a * b;

    std::cout << echecs << " echec(s)\n";
    return echecs == 0 ? 0 : 1;
}