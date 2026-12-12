#include "audiobook.h"

Audiobook::Audiobook(double preco) : Digital(preco) {}

string Audiobook::getTipo() const {
    return "Audiobook";
}
