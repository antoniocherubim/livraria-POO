#include "livraria.h"
#include<map>
#include<string>
#include <fstream>
#include <sstream>
#include "../formato/fisico/fisico.h"
#include "../formato/digital/ebook/ebook.h"
#include "../formato/digital/audiobook/audiobook.h"

using namespace std;

void Livraria::carregarCSV() {
    ifstream arquivoLivros("livros.csv");
    string linha;
    while (getline(arquivoLivros, linha)) {
        stringstream dados(linha);
        string id, titulo, autor, tipo, preco, estoque;
        getline(dados, id, ';');
        getline(dados, titulo, ';');
        getline(dados, autor, ';');
        Livro livro(stoi(id), titulo, autor);

        while (getline(dados, tipo, ';')) {
            getline(dados, preco, ';');
            getline(dados, estoque, ';');
            if (tipo == "Fisico")
                livro.adicionarFormato(make_shared<Fisico>(stoi(estoque), stod(preco)));
            else if (tipo == "Ebook")
                livro.adicionarFormato(make_shared<Ebook>(stod(preco)));
            else if (tipo == "Audiobook")
                livro.adicionarFormato(make_shared<Audiobook>(stod(preco)));
        }
        cadastrarLivro(livro);
    }

    ifstream arquivoClientes("clientes.csv");
    while (getline(arquivoClientes, linha)) {
        stringstream dados(linha);
        string id, nome, endereco, email;
        getline(dados, id, ';');
        getline(dados, nome, ';');
        getline(dados, endereco, ';');
        getline(dados, email);
        cadastrarCliente(Cliente(stoi(id), nome, endereco, email));
    }
}

void Livraria::salvarCSV() const {
    ofstream arquivoLivros("livros.csv");
    ofstream arquivoClientes("clientes.csv");
    for (const auto& [id, livro] : livros) {
        arquivoLivros << id << ';' << livro.getTitulo() << ';' << livro.getAutor();
        for (const auto& [tipo, formato] : livro.getFormatos()) {
            int estoque = 0;
            if (tipo == "Fisico")
                estoque = dynamic_cast<const Fisico&>(*formato).getEstoque();
            arquivoLivros << ';' << tipo << ';' << formato->getPreco() << ';' << estoque;
        }
        arquivoLivros << '\n';
    }
    for (const auto& [id, cliente] : clientes)
        arquivoClientes << id << ';' << cliente.getNome() << ';'
                        << cliente.getEndereco() << ';' << cliente.getEmail() << '\n';
}

bool Livraria::cadastrarLivro(Livro livro) {
    return livros.emplace(livro.getId(), livro).second;
}

Livro* Livraria::buscarLivro(int id) {
    if (livros.count(id) == 0){
        return nullptr;
    }
    
    return &livros.at(id);
}

void Livraria::listarLivros() const {
    for (const auto& [id, livro] : livros){
        cout << id << " : " << livro.getTitulo() << endl;
    }
}

bool Livraria::atualizarLivro(int id, string titulo, string autor) {
    Livro* livro = buscarLivro(id);
    if (livro == nullptr){
        return false;
    }
    livro->atualizar(titulo, autor);
    return true;
}

bool Livraria::excluirLivro(int id) {
    return livros.erase(id) > 0;
}

bool Livraria::cadastrarCliente(Cliente cliente) {
    return clientes.emplace(cliente.getId(), cliente).second;
}

Cliente* Livraria::buscarCliente(int id) {
    if (clientes.count(id) == 0){
        return nullptr;
    }
    return &clientes.at(id);
}

void Livraria::listarClientes() const {
    for (const auto& [id, cliente] : clientes) {
        cout << id << " : " << cliente.getNome() << " - "
             << cliente.getEmail() << " - "
             << cliente.getEndereco() << endl;
    }
}

bool Livraria::atualizarCliente(int id, string nome, string endereco, string email) {
    Cliente* cliente = buscarCliente(id);
    if (cliente == nullptr){
        return false;
    }
    cliente->atualizar(nome, endereco, email);
    return true;
}

bool Livraria::excluirCliente(int id) {
    return clientes.erase(id) > 0;
}
