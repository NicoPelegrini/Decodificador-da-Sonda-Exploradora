/*
    Trabalho II — Sonda Exploradora
    Grupo 01
    Feito por: NICOLLY PELEGRINI - 2333481
               JULIA MERSCHBACHER - 2376150
               VICTOR HUGO PAGOTTI - 2328597
*/
#ifndef ARVOREPREFIXO_H 
#define ARVOREPREFIXO_H

#include <string>

// Resultados possíveis da construção da árvore (retornados pelo metodo reconstruir)
const int ArvoreValida = 0;             // árvore completa e válida
const int ArvoreIncompleta = 1;         // a linha terminou antes de a árvore ficar completa
const int ArvoreCaractereExtra = 2;     // sobraram caracteres depois de completar a árvore
const int ArvoreUnicoSimbolo = 3;       // a árvore só tem um símbolo (a raiz é uma folha)


typedef char TreeEntry;
class ArvorePrefixo{
    public: 
        ArvorePrefixo();
        ~ArvorePrefixo();
        bool empty();
        void clear();
        int reconstruir(const std::string &arvore); 
        void exibirCaminho();
        bool decodificar(const std::string &bits, std::string &mensagem);
    
    private:
        struct TreeNode;
        typedef TreeNode* TreePointer; // TreePointer é um ponteiro para a estrutura TreeNode.
        
        struct TreeNode{
            TreeEntry entry; 
            TreePointer leftNode, rightNode;
        };

        TreePointer root;
        
        void clear(TreePointer &x); // Tem versão private por causa do TreePointer
        bool reconstruir(const std::string &arvore, std::string::size_type &indice, TreePointer &x); // Construção da arvore a partir da preordem e percurso que gera a tabela de codigos devem ser recursivos.
        void exibirCaminho(TreePointer &x, const std::string &caminho);
        bool ehFolha(TreePointer x);
};

#endif
