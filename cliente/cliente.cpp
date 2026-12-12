#include "cliente.h"
#include <string>

using namespace std;

Cliente::Cliente(int id, string nome, string endereco, string email)
    : id(id), nome(nome), endereco(endereco), email(email) {}

int Cliente::getId() const{
    return id;
}

string Cliente::getNome() const{
    return nome;
}

string Cliente::getEndereco() const{
    return endereco;
}

string Cliente::getEmail() const{
    return email;
}

Carrinho& Cliente::getCarrinho() {
    return carrinho; 
}

void Cliente::atualizar(string nome, string endereco, string email) {
    if (nome != ""){
        this->nome = nome;
    }

    if (endereco != ""){
        this->endereco = endereco;
    }

    if(email != "") {
        this->email = email;
    }
}

bool Cliente::comprar(){
    return this->carrinho.finalizarCompra(this->endereco, this->email, this->nome);
}
