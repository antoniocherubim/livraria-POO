#include "ebook.h"

Ebook::Ebook(double preco) : Digital(preco) {}

string Ebook::getTipo() const {
    return "Ebook";
}
