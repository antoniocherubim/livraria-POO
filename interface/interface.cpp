#include "interface.h"
#include <iostream>
#include <string>
#include <memory>
#include <sstream>

#include "../formato/fisico/fisico.h"
#include "../formato/digital/ebook/ebook.h"
#include "../formato/digital/audiobook/audiobook.h"


using namespace std;

template <typename T>
void lerNumero(T& valor) {
    string linha;
    getline(cin >> ws, linha);
    istringstream(linha) >> valor;
}

Interface::Interface(Livraria& livraria) : livraria(livraria) {}

void Interface::executar() {
    int opcao = -1;

    do{
        cout << "======================="
             << "SISTEMA LIVRARIA"
             << "=======================\n"
             << "1 - Gerenciar Livros\n"
             << "2 - Gerenciar Clientes\n"
             << "3 - Realizar Compra\n"
             << "0 - Sair\n" << endl;
        lerNumero(opcao);
            switch (opcao){
                case 1:
                    menuLivros();
                    break;
                case 2:
                    menuClientes();
                    break;
                case 3:
                    menuCompras();
                    break;
                case 0:
                    break;
                default:
                    cout << "Opção inválida";
                    break;
                }
    }while (opcao != 0);
}

void Interface::menuLivros() {

    int opcao;


    do{
        cout << "======================="
            << "GERENCIAR LIVROS"
            << "=======================\n"
            << "1 - Cadastrar livro\n"
            << "2 - Buscar livro\n"
            << "3 - Listar livros\n"
            << "4 - Atualizar livro\n"
            << "5 - Excluir livro\n"
            << "6 - Adicionar formato\n"
            << "7 - Remover formato\n"
            << "8 - Atualizar preco\n"
            << "9 - Repor estoque\n"
            << "0 - Voltar" << endl;

        lerNumero(opcao);

        switch (opcao){          
            case 1: {
                int id;
                string titulo;
                string autor;
                cout << "Entre com o titulo: " << endl;
                getline(cin >> ws, titulo);
                cout << "Entre com o autor: " << endl;
                getline(cin >> ws, autor);
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Livro livro(id, titulo, autor);

                if (livraria.cadastrarLivro(livro)){
                    cout << "Livro cadastrado com sucesso!" << endl;
                } else {
                    cout << "Livro já cadastrado." << endl;
                }
                break;
            }
            case 2: {
                int id;
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Livro* livro = livraria.buscarLivro(id);
                if (livro != nullptr){
                    cout << "Titulo: " << livro->getTitulo() << endl;
                    cout << "Autor: " << livro->getAutor() << endl;
                    livro->listarFormatos();
                } else {
                    cout << "Livro não encontrado." << endl;
                }
                break;
            }
            case 3: {
                livraria.listarLivros();
                break;
            }
            case 4: {
                int id; string titulo; string autor;
                cout << "Entre com o id do livro a ser atualizado: " << endl;
                lerNumero(id);
                cout << "Entre com o novo titulo: " << endl;
                getline(cin >> ws, titulo);
                cout << "Entre com o novo autor: " << endl;
                getline(cin >> ws, autor);
                Livro* livro = livraria.buscarLivro(id);
                if (livro != nullptr){
                    if (livraria.atualizarLivro(id, titulo, autor)) {
                        cout << "Livro atualizado com sucesso!" << endl;
                    } else {
                        cout << "Erro ao atualizar livro." << endl;
                    } 
                } else {
                    cout << "Livro não encontrado" << endl;
                }
                break;
            }
            case 5: {
                int id;
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                if (livraria.excluirLivro(id)){
                    cout << "Livro excluído com sucesso!" << endl;
                } else {
                    cout << "Livro não encontrado." << endl;
                };
                break;
            }
            case 6: {
                // adicionar formato
                int id;
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Livro* livro = livraria.buscarLivro(id);
                if (livro != nullptr) {
                    double preco;
                    string tipo;
                    cout << "Entre com o tipo(Fisico, Audiobook, Ebook): " << endl;
                    getline(cin >> ws, tipo);
                    shared_ptr<Formato> formato = livro->getFormato(tipo);
                    if (formato != nullptr) {
                        cout << "Formato já cadastrado." << endl;
                    } else {
                        cout << "Entre com o preco: " << endl;
                        lerNumero(preco);
                        if (tipo == "Fisico"){
                            int estoque;
                            cout << "Entre com o estoque: " << endl;
                            lerNumero(estoque);
                            formato = make_shared<Fisico>(estoque, preco);
                        } else if (tipo == "Ebook"){
                            formato = make_shared<Ebook>(preco);
                        } else if (tipo == "Audiobook") {
                            formato = make_shared<Audiobook>(preco);
                        } else{
                            cout << "Tipo Inválido." << endl;
                            break;
                        }
                        livro->adicionarFormato(formato);
                        cout << "Formato adicionado com sucesso!" << endl;
                    };
                } else {
                    cout << "Livro não encontrado." << endl;
                };
                break;
            }
            case 7: {
                //remover formato
                int id;
                string tipo;
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Livro* livro = livraria.buscarLivro(id);
                if (livro != nullptr) {
                    cout << "Entre com o tipo: " << endl;
                    getline(cin >> ws, tipo);
                    livro->removerFormato(tipo);
                } else{
                    cout << "Livro não encontrado." << endl;
                };
                break;
            }
            case 8: {
                // atualizar preco
                string tipo;
                int id;
                double preco;
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Livro* livro = livraria.buscarLivro(id);
                if (livro != nullptr){
                    cout << "Entre com o tipo: " << endl;
                    getline(cin >> ws, tipo);
                    shared_ptr formato = livro->getFormato(tipo);
                    if (formato != nullptr) {
                        cout << "Entre com o preço: " << endl;
                        lerNumero(preco);
                        formato->setPreco(preco);
                        cout << "Preço atualizado!" << endl;
                    } else {
                        cout << "Formato não cadastrado." << endl;
                    }
                } else cout << "Livro não encontrado." << endl;
                break;
            } 
            case 9: {
                //repos estoque
                int id;
                int quantidade;

                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Livro* livro = livraria.buscarLivro(id);
                if (livro!=nullptr){
                    shared_ptr formato = livro->getFormato("Fisico");
                    if (formato!=nullptr){
                        cout << "Entre com a quantidade: " << endl;
                        lerNumero(quantidade);
                        formato->reporEstoque(quantidade);
                        cout << quantidade << "foram adicionadas no estoque." << endl;
                    } else{
                        cout << "Livro não possui formato físico." << endl;
                    }
                }else cout << "Livro não encontrado." << endl;
                break;
            }
            case 0: {
                break;
            }
        };
        }while(opcao!=0);
}


void Interface::menuClientes() {

    int opcao;


    do{
        cout << "======================="
            << "GERENCIAR CLIENTES"
            << "=======================\n"
            << "1 - Cadastrar cliente\n"
            << "2 - Buscar cliente\n"
            << "3 - Listar Clientes\n"
            << "4 - Atualizar cliente\n"
            << "5 - Excluir cliente\n"
            << "0 - Voltar" << endl;

        lerNumero(opcao);

        switch (opcao){          
            case 1: {
                int id;
                string nome;
                string endereco;
                string email;
                cout << "Entre com o nome: " << endl;
                getline(cin >> ws, nome);
                cout << "Entre com o endereco: " << endl;
                getline(cin >> ws, endereco);
                cout << "Entre com o email: " << endl;
                getline(cin >> ws, email);
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Cliente cliente(id, nome, endereco, email);

                if (livraria.cadastrarCliente(cliente)){
                    cout << "Cliente cadastrado com sucesso!" << endl;
                } else {
                    cout << "Cliente já cadastrado." << endl;
                }
                break;
            }
            case 2: {
                int id;
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                Cliente* cliente = livraria.buscarCliente(id);
                if (cliente != nullptr){
                    cout << "Nome: " << cliente->getNome() << endl;
                    cout << "Email: " << cliente->getEmail() << endl;
                    cout << "Endereco: " << cliente->getEndereco() << endl;
                } else {
                    cout << "Cliente não encontrado." << endl;
                }
                break;
            }
            case 3: {
                livraria.listarClientes();
                break;
            }
            case 4: {
                int id; string nome; string endereco; string email;
                cout << "Entre com o id do livro a ser atualizado: " << endl;
                lerNumero(id);
                cout << "Entre com o novo nome: " << endl;
                getline(cin >> ws, nome);
                cout << "Entre com o novo endereco: " << endl;
                getline(cin >> ws, endereco);
                Cliente* cliente = livraria.buscarCliente(id);
                if (cliente != nullptr){
                    if (livraria.atualizarCliente(id, nome, endereco, email)) {
                        cout << "Cliente atualizado com sucesso!" << endl;
                    } else {
                        cout << "Erro ao atualizar cliente." << endl;
                    } 
                } else {
                    cout << "Cliente não encontrado" << endl;
                }
                break;
            }
            case 5: {
                int id;
                cout << "Entre com o id: " << endl;
                lerNumero(id);
                if (livraria.excluirCliente(id)){
                    cout << "Cliente excluído com sucesso!" << endl;
                } else {
                    cout << "Cliente não encontrado." << endl;
                };
                break;
            }
            case 0: {
                break;
            }
                

        };
        }while(opcao!=0);
}

void Interface::menuCompras() {

    int id;
    int opcao;

    cout << "Entre com o id do cliente (ou digite 0 para sair): " << endl;
    lerNumero(id);

    if (id==0) return;
    Cliente* cliente = livraria.buscarCliente(id);
    if (cliente==nullptr){
        cout << "Cliente não encontrado." << endl;
        return;
    }

    Carrinho& carrinho = cliente->getCarrinho();
    do{
        cout << "==========================="
            << "      MENU DE COMPRAS"
            << "===========================\n"
            << "1 - Consultar catálogo\n"
            << "2 - Adicionar item ao carrinho\n"
            << "3 - Remover item do carrinho\n"
            << "4 - Visualizar carrinho\n"
            << "5 - Finalizar compra\n"
            << "6 - Limpar carrinho\n"
            << "0 - Voltar" << endl;
        lerNumero(opcao);

        switch (opcao)
        {
        case 1: {
            livraria.listarLivros();
            break;
        }
        case 2: {
            int id;
            string tipo;
            int quantidade;
            cout << "Entre com o id do livro: " << endl;
            lerNumero(id);
            Livro* livro = livraria.buscarLivro(id);
            if (livro != nullptr){
                cout << "Entre com o tipo: " << endl;
                getline(cin >> ws, tipo);
                cout << "Entre com a quantidade: " << endl;
                lerNumero(quantidade);
                if(carrinho.adicionar(*livro, tipo, quantidade))
                    cout << "Item adicionado com Sucesso!" << endl;
                else cout << "Erro ao adicionar item." << endl;
            }
            break;
        }
        case 3: {
            int indice;
            cout << "Entre com o indice do item que deseja remover: " << endl;
            lerNumero(indice);
            carrinho.remover(indice);
            cout << "Item removido com sucesso!" << endl;
            break;
        }
        case 4: {
            //Visualizar carrinho
            carrinho.listar();
            break;
        }
        case 5: {
            //Finalizar compra
            if (cliente->comprar())
                cout << "Compra Realizada!" << endl;
            else cout << "Erro ao realizar compra." << endl;
            break;
        }
        case 6: {
            carrinho.limpar();
            cout << "Carrinho limpo!" << endl;
            break;
        }
        case 0:
            break;
        }
    } while (opcao != 0);

}
