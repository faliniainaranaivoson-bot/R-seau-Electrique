#pragma once

#include <cstddef>
#include <iostream>

namespace pg
{

    template <class T>
    class DynamicArray
    {
    private:
        T *data;
        int size;
        int capacity;

    public:
        using iterator = T *;

        DynamicArray() : data(nullptr), size(0), capacity(0) {}
        DynamicArray(int c, DynamicArray<T> *d = nullptr);
        ~DynamicArray();
        DynamicArray(const DynamicArray<T> &autre);
        DynamicArray<T> &operator=(const DynamicArray<T> &autre);

        T &operator[](int i);
        const T &operator[](int i) const;
        int taille() const;
        void push_back(T valeur);
        iterator begin();
        iterator end();
        void erase(iterator it);
    };

    template <class T>
    DynamicArray<T>::DynamicArray(int c, DynamicArray<T> *d) : capacity(c), data(d) {}

    template <class T>
    DynamicArray<T>::DynamicArray(const DynamicArray<T> &autre) : size(autre.size), capacity(autre.capacity)
    {
        if (autre.data != nullptr)
        {
            data = new DynamicArray<T>(*autre.data);
        }
    }

    template <class T>
    DynamicArray<T> &DynamicArray<T>::operator=(const DynamicArray<T> &autre)
    {
        if (this != &autre)
        {
            delete data;
            size = autre.size;
            capacity = autre.capacity;
            if (autre.data == nullptr)
            {
                data = nullptr;
            }
            else
            {
                data = new DynamicArray<T>(*autre.data);
            }
        }
        return *this;
    }

    template <class T>
    DynamicArray<T>::~DynamicArray()
    {
        delete data;
    }

    template <class T>
    T &DynamicArray<T>::operator[](int index)
    {
        if (index < 0 || index >= capacity)
        {
            std::cerr << "index hors limite, valeur par défaut : ";
            static T valeurDefaut = T();
            return valeurDefaut;
        }
        return data[index];
    }

    template <class T>
    const T &DynamicArray<T>::operator[](int index) const
    {
        if (index < 0 || index >= capacity)
        {
            std::cerr << "index hors limite, valeur par défaut : ";
            static T valeurDefaut = T();
            return valeurDefaut;
        }
        return data[index];
    }

    template <class T>
    int DynamicArray<T>::taille() const
    {
        return size;
    }
}