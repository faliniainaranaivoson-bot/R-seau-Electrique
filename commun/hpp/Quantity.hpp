#pragma once

#include <ostream>
#include <iostream>
#include <stdexcept>
namespace pg
{
    struct PowerTag
    {
    };
    struct EnergyTag
    {
    };
    struct DurationTag
    {
    };

    template <class Tag>
    class Quantity
    {
    private:
        double value;

    public:
        Quantity() : value(0.0) {}
        explicit Quantity(double v) : value(v)
        {
            if (v < 0)
            {
                throw std::invalid_argument("Quantity : la valeur ne peut pas etre negative");
            }
        }

        // ~Quantity();

        Quantity<Tag> operator+(const Quantity<Tag> &autre) const;
        Quantity<Tag> operator-(const Quantity<Tag> &autre) const;
        Quantity<Tag> operator*(double facteur) const;
        Quantity<Tag> operator/(double diviseur) const;

        Quantity<Tag> &operator+=(const Quantity<Tag> &autre);
        Quantity<Tag> &operator-=(const Quantity<Tag> &autre);
        Quantity<Tag> &operator*=(double facteur);
        Quantity<Tag> &operator/=(double diviseur);

        bool operator==(const Quantity<Tag> &autre) const;
        bool operator!=(const Quantity<Tag> &autre) const;
        bool operator<(const Quantity<Tag> &autre) const;
        bool operator>(const Quantity<Tag> &autre) const;
        bool operator<=(const Quantity<Tag> &autre) const;
        bool operator>=(const Quantity<Tag> &autre) const;

        double getValue() const { return value; }

        template <class U>
        friend std::ostream &operator<<(std::ostream &os, const Quantity<U> &q);
    };

    using Power = Quantity<PowerTag>;
    using Energy = Quantity<EnergyTag>;
    using Duration = Quantity<DurationTag>;

    template <class Tag>
    Quantity<Tag> Quantity<Tag>::operator+(const Quantity<Tag> &autre) const
    {
        return Quantity<Tag>(value + autre.value);
    }

    template <class Tag>
    Quantity<Tag> Quantity<Tag>::operator-(const Quantity<Tag> &autre) const
    {
        // passe par -= : le resultat s'arrete a 0, sans lancer d'exception
        Quantity<Tag> resultat(*this);
        return resultat -= autre;
    }

    template <class Tag>
    Quantity<Tag> Quantity<Tag>::operator*(double facteur) const
    {
        return Quantity<Tag>(value * facteur);
    }

    template <class Tag>
    Quantity<Tag> Quantity<Tag>::operator/(double facteur) const
    {
        if (facteur == 0)
        {
            std::cerr << "Le diviseur ne doit pas être null";
            return Quantity<Tag>(0.0);
        }
        return Quantity<Tag>(value / facteur);
    }

    template <class Tag>
    Quantity<Tag> &Quantity<Tag>::operator+=(const Quantity<Tag> &autre)
    {
        value += autre.value;
        return *this;
    }

    template <class Tag>
    Quantity<Tag> &Quantity<Tag>::operator-=(const Quantity<Tag> &autre)
    {
        value = (value < autre.value) ? 0 : value - autre.value;
        return *this;
    }

    template <class Tag>
    Quantity<Tag> &Quantity<Tag>::operator*=(double facteur)
    {
        value *= facteur;
        return *this;
    }

    template <class Tag>
    Quantity<Tag> &Quantity<Tag>::operator/=(double facteur)
    {
        if (facteur == 0)
        {
            std::cerr << "Le diviseur ne doit pas être null";
            value = 0;
        }
        else
        {
            value /= facteur;
        }

        return *this;
    }

    template <class Tag>
    bool Quantity<Tag>::operator==(const Quantity<Tag> &autre) const
    {
        return value == autre.value;
    }

    template <class Tag>
    bool Quantity<Tag>::operator!=(const Quantity<Tag> &autre) const
    {
        return value != autre.value;
    }

    template <class Tag>
    bool Quantity<Tag>::operator<(const Quantity<Tag> &autre) const
    {
        return value < autre.value;
    }

    template <class Tag>
    bool Quantity<Tag>::operator>(const Quantity<Tag> &autre) const
    {
        return value > autre.value;
    }

    template <class Tag>
    bool Quantity<Tag>::operator<=(const Quantity<Tag> &autre) const
    {
        return value <= autre.value;
    }

    template <class Tag>
    bool Quantity<Tag>::operator>=(const Quantity<Tag> &autre) const
    {
        return value >= autre.value;
    }

    template <class U>
    std::ostream &operator<<(std::ostream &os, const Quantity<U> &q)
    {
        return os << q.value;
    }

    inline Energy operator*(const Power &p, const Duration &d)
    {
        return Energy(p.getValue() * d.getValue());
    }
}
