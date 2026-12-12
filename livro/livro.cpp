#include "livro.h"
#include <map>
#include <memory>
#include <string>
#include <iostream>

using namespace std;

Livro::Livro(int id, string titulo, string autor) {
    this->id = id;
    this->titulo = titulo;
    this->autor = autor; 
}

int Livro::getId() const {
    return id;
}

string Livro::getTitulo() const {
    return titulo;
}

string Livro::getAutor() const {
    return autor;
}

void Livro::atualizar(string titulo, string autor) {
    if (titulo != ""){
        this->titulo = titulo;
    }
    if (autor != ""){
        this->autor = autor;
    }
}

void Livro::adicionarFormato(shared_ptr<Formato> formato) {
    formatos[formato->getTipo()] = formato;
}

void Livro::removerFormato(string tipo) {
    formatos.erase(tipo);
}

shared_ptr<Formato> Livro::getFormato(string tipo) const {
    if (formatos.count(tipo) == 0) {
        return nullptr;
    }
    return formatos.at(tipo);
}

const map<string, shared_ptr<Formato>>& Livro::getFormatos() const {
    return formatos;
}

void Livro::listarFormatos() const{
    for (const auto& [tipo, formato] : formatos) {
        cout << tipo << " - R$ " << formato->getPreco() << endl;
    }
}
