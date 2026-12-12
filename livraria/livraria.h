#ifndef LIVRARIA_H
#define LIVRARIA_H

#include "../cliente/cliente.h"
#include "../livro/livro.h"
#include<map>
#include<string>

using namespace std;

class Livraria {
    private:
        map<int, Livro> livros;
        map<int, Cliente> clientes;

    public:
        void carregarCSV();
        void salvarCSV() const;
        bool cadastrarLivro(Livro livro);
        Livro* buscarLivro(int id);
        void listarLivros() const;
        bool atualizarLivro(int id, string titulo, string autor);
        bool excluirLivro(int id);
        bool cadastrarCliente(Cliente cliente);
        Cliente* buscarCliente(int id);
        void listarClientes() const;
        bool atualizarCliente(int id, string nome, string endereco, string email);
        bool excluirCliente(int id);
};       

#endif
