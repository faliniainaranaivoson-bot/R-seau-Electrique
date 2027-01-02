#pragma once

#include <stdexcept> // std::out_of_range
#include <utility>   // std::move, std::swap

namespace pg
{
    template <class T>
    class DynamicArray
    {
    private:
        T *data = nullptr; // tableau sur le tas
        int size = 0;      // nombre d'éléments rangés
        int capacity = 0;  // nombre de cases réservées

        void verifier(int i) const
        {
            if (i < 0 || i >= size)
                throw std::out_of_range("DynamicArray : index hors limites");
        }

    public:
        using iterator = T *;
        using const_iterator = const T *;

        DynamicArray() = default;
        ~DynamicArray()
        {
            delete[] data;
        }

        // on réserve un autre tableau et on recopie chaque élément
        DynamicArray(const DynamicArray &autre)
        {
            data = new T[autre.size]();
            size = autre.size;
            capacity = autre.size;
            for (int i = 0; i < size; ++i)
                data[i] = autre.data[i];
        }

        // on échange les pointeurs sans recopie lente (surtout si tab est grand)
        DynamicArray(DynamicArray &&autre) noexcept
        {
            echanger(autre);
        }

        // Sert à la fois pour la copie et le déplacement "autre" est passé par valeur
        DynamicArray &operator=(DynamicArray autre) noexcept
        {
            echanger(autre);
            return *this;
        }

        void echanger(DynamicArray &autre) noexcept
        {
            std::swap(data, autre.data);
            std::swap(size, autre.size);
            std::swap(capacity, autre.capacity);
        }

        T &operator[](int i)
        {
            verifier(i);
            return data[i];
        }

        const T &operator[](int i) const
        {
            verifier(i);
            return data[i];
        }

        int taille() const
        {
            return size;
        }

        void push_back(T valeur)
        {
            if (size == capacity)
            {
                // si plein on double la place (ajouts rapides en moyenne)
                int nouvelle = capacity == 0 ? 4 : capacity * 2;
                T *tab = new T[nouvelle]();
                for (int i = 0; i < size; ++i)
                    tab[i] = std::move(data[i]); // move nécessaire pour unique_ptr
                delete[] data;
                data = tab;
                capacity = nouvelle;
            }
            data[size++] = std::move(valeur);
        }

        // elle supprime un élément en gardant l'ordre des autres (utile pour le délestage)
        void erase(iterator it)
        {
            if (it < begin() || it >= end())
                throw std::out_of_range("DynamicArray : erase hors limites");
            for (; it + 1 != end(); ++it)
                *it = std::move(*(it + 1));
            --size;
            data[size] = T(); // libère la dernière case
        }

        // begin/end permettent d'écrire for (auto &x : tableau)
        iterator begin()
        {
            return data;
        }

        iterator end()
        {
            return data + size;
        }

        const_iterator begin() const
        {
            return data;
        }

        const_iterator end() const
        {
            return data + size;
        }
    };
}