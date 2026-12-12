#include "fisico.h"
#include <iostream>

Fisico::Fisico(int estoque, double preco)
    : Formato(preco) {
        this->estoque = estoque;
    }

int Fisico::getEstoque() const {
    return estoque;
}

void Fisico::reporEstoque(int quantidade) {
    estoque += quantidade;
}

string Fisico::getTipo() const {
    return "Fisico";
}

bool Fisico::verificarDisponibilidade(int quantidade) const {
    return estoque >= quantidade;
}

void Fisico::baixarEstoque(int quantidade) {
    estoque -= quantidade;
}

void Fisico::entregar(string /* email */, string endereco, string nome) const {
    std::cout << "Entregando para " << nome << " em " << endereco << std::endl;
}
