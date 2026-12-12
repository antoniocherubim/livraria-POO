#include "formato.h"

Formato::Formato(double preco) {
    setPreco(preco);
}

double Formato::getPreco() const {
    return preco;
} 

void Formato::setPreco(double preco){
    this->preco = preco;
}