#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
#include "../carrinho/carrinho.h"

using namespace std;

class Cliente{
    private:
        int id;
        string nome;
        string endereco;
        string email;
        Carrinho carrinho;

    public:
        Cliente(int id, string nome, string endereco, string email);
        int getId() const;
        string getNome() const;
        string getEndereco() const;
        string getEmail() const;
        Carrinho& getCarrinho();
        void atualizar(string nome, string endereco, string email);
        bool comprar();
};

#endif