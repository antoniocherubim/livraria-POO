#include "itemCarrinho.h"
#include <string>
#include <iostream>
#include <memory>

using namespace std;

ItemCarrinho::ItemCarrinho(string titulo, shared_ptr<Formato> formato, int quantidade)
    : titulo(titulo), formato(formato), quantidade(quantidade) {}

int ItemCarrinho::getQuantidade() const {
    return quantidade;
}

shared_ptr<Formato> ItemCarrinho::getFormato() const {
    return this->formato;
}

double ItemCarrinho::calcularSubtotal() const {
    return (this->formato->getPreco())*(this->quantidade);
}

bool ItemCarrinho::verificarDisponibilidade() const {
    return this->formato->verificarDisponibilidade(this->getQuantidade());
}

void ItemCarrinho::baixarEstoque() {
    this->formato->baixarEstoque(this->getQuantidade());
}

void ItemCarrinho::entregar(string email, string endereco, string nome) const {
    formato->entregar(email, endereco, nome);
}

void ItemCarrinho::exibir() const {
    cout << this->titulo << " - "
        << this->formato->getTipo() 
        << " x " << quantidade
        << " - R$ " << calcularSubtotal() << endl;
}
