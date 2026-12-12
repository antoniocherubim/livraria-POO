#ifndef LIVRO_H
#define LIVRO_H

#include <string>
#include <map>
#include <memory>
#include "../formato/formato.h"

using namespace std;

class Livro {
    private:
        int id;
        string titulo;
        string autor;
        map<string, shared_ptr<Formato>> formatos;
    
    public:
        Livro(int id, string titulo, string autor);
        int getId() const;
        string getTitulo() const;
        string getAutor() const;
        void atualizar(string titulo, string autor);
        void adicionarFormato(shared_ptr<Formato> formato);
        void removerFormato(string tipo);
        shared_ptr<Formato> getFormato(string tipo) const;
        const map<string, shared_ptr<Formato>>& getFormatos() const;
        void listarFormatos() const;
};

#endif
