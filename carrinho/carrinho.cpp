#include "carrinho.h"
#include <vector>
#include <iostream>
#include "../itemCarrinho/itemCarrinho.h"

using namespace std;


bool Carrinho::adicionar(Livro& livro, string tipo, int quantidade) {
    string titulo = livro.getTitulo();
    shared_ptr<Formato> formato = livro.getFormato(tipo);
    if (!formato) {
        return false;
    }
    ItemCarrinho item(titulo, formato, quantidade);

    if (item.verificarDisponibilidade()){
        itens.push_back(item);

        return true;
    }

    return false;
}


void Carrinho::remover(int indice) {
    this->itens.erase(itens.begin() + indice);
}

double Carrinho::calcularTotal() const{
    double total = 0;

    for (const ItemCarrinho& item : this->itens){
        total+=item.calcularSubtotal();
    }

    return total;
}

bool Carrinho::verificarDisponibilidade() const{
    for (const ItemCarrinho& item: this->itens){
        if (!(item.verificarDisponibilidade()))
            return false;
    }
    return true;
}

void Carrinho::listar() const{
    cout << "CARRINHO:" << endl;
    for (const ItemCarrinho& item: this->itens){
        item.exibir(); 
    }
}

void Carrinho::limpar() {
    this->itens.clear();
}

bool Carrinho::finalizarCompra(string endereco, string email, string nome){
    if (!this->verificarDisponibilidade()){
        return false;
    };
    
    for (ItemCarrinho& item : this->itens){
        item.baixarEstoque();
        item.entregar(email, endereco, nome);
    }

    this->limpar();
    return true;
}
