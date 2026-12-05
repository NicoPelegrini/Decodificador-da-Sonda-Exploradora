/*
    Trabalho II — Sonda Exploradora
    Grupo 01
    Feito por: NICOLLY PELEGRINI - 2333481
               JULIA MERSCHBACHER - 2376150
               VICTOR HUGO PAGOTTI - 2328597
*/
#include <iostream>
#include "ArvorePrefixo.h"
using namespace std;

ArvorePrefixo::ArvorePrefixo(){
    root = NULL;
}

ArvorePrefixo::~ArvorePrefixo(){ 
    clear();
}

void ArvorePrefixo::clear(){
    clear(root);
    root = NULL;
}

void ArvorePrefixo::clear(TreePointer &x){ 
    if(x != NULL){
        clear(x->leftNode);
        clear(x->rightNode);
        delete x;
        x = NULL;
    }
}

bool ArvorePrefixo::empty(){
    return(root == NULL);
}

bool ArvorePrefixo::ehFolha(TreePointer x){
    // Se x não for nulo e filho esquerdo for nulo e filho direito for nulo = folha
    return (x != NULL && x->leftNode == NULL && x->rightNode == NULL);
}

int ArvorePrefixo::reconstruir(const string &arvore){
    string::size_type indice = 0; // posição do proximo caractere

    clear();

    if(!reconstruir(arvore, indice, root)) return ArvoreIncompleta; // linha acabou antes da arvore ficar completa

    if(indice < arvore.size()) return ArvoreCaractereExtra;

    if(ehFolha(root)) return ArvoreUnicoSimbolo;

    return ArvoreValida;

}

bool ArvorePrefixo::reconstruir(const string &arvore, string::size_type &indice, TreePointer &x){
    if(indice >= arvore.size()) return false; // acabaram os caracteres, mas ainda falta um nó

    x = new TreeNode;
    x->entry = arvore[indice];
    x->leftNode = NULL;
    x->rightNode = NULL;
    indice++;

    if(x->entry != '*') return true; // simbolo lido

    if(!reconstruir(arvore, indice, x->leftNode)) return false;

    return reconstruir(arvore, indice, x->rightNode);

}

void ArvorePrefixo::exibirCaminho(){
    cout << "\nSimbolo Bits Codigo" << endl;
    exibirCaminho(root, "");

}

void ArvorePrefixo::exibirCaminho(TreePointer &x, const string &caminho){
    if (x != NULL){
        if(ehFolha(x)){ // Se for folha, imprime o caractere e o caminho
            cout << "'" << x->entry << "' " << caminho.size() << " " << caminho << endl;

        }else{
            exibirCaminho(x->leftNode, caminho + "0");
            exibirCaminho(x->rightNode, caminho + "1");
        }
    }
}

bool ArvorePrefixo::decodificar(const string &bits, string &mensagem){
    TreePointer t = root; // nó atual do percurso

    mensagem = "";
    if(root == NULL) return false;

    for(size_t i = 0; i < bits.size(); i++){
        if(bits[i] == '0'){
            t = t->leftNode;
        }else{
            t = t->rightNode;
        }

        if(t == NULL) return false; // só ocorre com árvore incompleta 

        if(ehFolha(t)){
            mensagem += t->entry; // símbolo decodificado
            t = root;            // volta à raiz para o próximo código
        }
    }

    // Se os bits acabaram fora da raiz, a mensagem terminou no meio de um código
    return (t == root);
}
