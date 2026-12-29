#pragma once

#include <ostream>
#include <iostream>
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
        explicit Quantity(double v)
        {
            if (v < 0)
            {
                std::cerr << "La valeur ne peut pas être négatif";
                value = 0;
                return;
            }
            value = v;
        };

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
        return Quantity<Tag>(value - autre.value);
    }

    template <class Tag>
    Quantity<Tag> Quantity<Tag>::operator*(double facteur) const
    {
        return Quantity<Tag>(value * facteur);
    }

    template <class Tag>
    Quantity<Tag> Quantity<Tag>::operator/(double facteur) const
    {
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
