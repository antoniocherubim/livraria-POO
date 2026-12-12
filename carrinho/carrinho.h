#ifndef CARRINHO_H
#define CARRINHO_H

#include <vector>
#include "../itemCarrinho/itemCarrinho.h"
#include "../livro/livro.h"
#include<iostream>

using namespace std;

class Carrinho {
    private:
        vector<ItemCarrinho> itens;

    public:
        bool adicionar(Livro& livro, string tipo, int quantidade);
        void remover(int indice);
        double calcularTotal() const;
        bool verificarDisponibilidade() const;
        void listar() const;
        void limpar();
        bool finalizarCompra(string endereco, string email, string nome);

};


#endif
