# Sistema de Livraria

Projeto de introdução à Programação Orientada a Objetos em C++. O programa roda no terminal e permite gerenciar livros, clientes e compras.

## Funcionalidades

- Cadastrar, buscar, listar, atualizar e excluir livros e clientes.
- Adicionar formatos físico, ebook e audiobook aos livros.
- Atualizar preços e repor o estoque dos livros físicos.
- Adicionar itens ao carrinho, remover itens e finalizar compras.
- Salvar e carregar livros e clientes em arquivos CSV.

## Como compilar e executar

É necessário ter um compilador C++ com suporte a C++17, como o `g++`. Na pasta do projeto, execute:

```bash
g++ -std=c++17 main.cpp interface/interface.cpp livraria/livraria.cpp livro/livro.cpp cliente/cliente.cpp carrinho/carrinho.cpp itemCarrinho/itemCarrinho.cpp formato/formato.cpp formato/fisico/fisico.cpp formato/digital/digital.cpp formato/digital/ebook/ebook.cpp formato/digital/audiobook/audiobook.cpp -o sistema
./sistema
```

Execute o programa a partir da pasta do projeto para que ele encontre os arquivos CSV. Use os números exibidos no menu para escolher uma operação; `0` volta ao menu anterior ou encerra o programa.

## Arquivos de dados

O programa lê os arquivos ao iniciar e os regrava ao sair pelo menu principal:

- `livros.csv`: uma linha por livro, no formato `id;titulo;autor;tipo;preco;estoque`. Os três últimos campos se repetem para cada formato do livro.
- `clientes.csv`: uma linha por cliente, no formato `id;nome;endereco;email`.

Os campos são separados por ponto e vírgula (`;`). Por isso, não use esse caractere nem quebras de linha em títulos, nomes, endereços ou outros campos de texto. O estoque dos formatos digitais é gravado como `0`. Carrinhos não são salvos.

## Organização do código

- `main.cpp`: inicia a livraria e o menu.
- `interface/`: menus e entrada de dados.
- `livraria/`: coleção de livros e clientes e persistência em CSV.
- `livro/`, `cliente/` e `carrinho/`: classes principais do sistema.
- `formato/`: classes dos formatos físico, ebook e audiobook.
