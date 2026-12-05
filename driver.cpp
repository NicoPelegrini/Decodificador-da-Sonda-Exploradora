/*
    Trabalho II — Sonda Exploradora
    Grupo 01
    Feito por: NICOLLY PELEGRINI - 2333481
               JULIA MERSCHBACHER - 2376150
               VICTOR HUGO PAGOTTI - 2328597

    Forma de uso:  
    Na pasta que contém os arquivos do trabalho, compile o programa com:
    g++ -std=c++98 driver.cpp ArvorePrefixo.cpp -o decodificador

    Em seguida, execute ".\decodificador.exe". No menu, escolha 1 e informe o nome (caso esteja na mesma pasta) ou caminho de um arquivo ".pre". 
    Escolha 1 novamente para decodificar outro arquivo ou 2 para encerrar.

*/
#include <iostream>
#include <fstream>
#include <string>
#include <sstream> // Para stringstream.
#include <iomanip> // Para fixed e setprecision.
#include <cstdlib> // Para exit(0)

#include "ArvorePrefixo.h"
using namespace std;

// Forma de uso:

// Resultados possíveis da validação da mensagem
const int mensagemValida = 0;
const int mensagemVazia = 1;
const int mensagemCaractereInvalido = 2;

// Transforma uma string em um inteiro, chamada na função validarInteiro:
bool converterString(const string &texto, int &valor){
    stringstream conversor(texto);
    char sobra; // Para verificar se sobrou caracteres invalidos após o numero.

    if(!(conversor >> valor)) return false; // Se a extração falhar (ex: texto sem numeros), retorna false.
    
    if(conversor >> sobra) return false; // Se ainda tiver caracteres para extrair após o numero (ex: 1ab), retorna false.

    return true;
}

// Validando entrada, chamada no procedimento menu:
int validarInteiro(const string &texto, int min, int max){
    string entrada;
    int valor; // Para armazenar o numero após conversão.

    while(true){
        cout << texto;

        if(!getline(cin, entrada)){ // Leitura falhou
            cout << "\nEntrada falhou, o programa sera finalizado.\n"; 
            std::exit(0); 
        }

        if(converterString(entrada, valor) && valor >= min && valor <= max) return valor;
        
        cout << "\nEntrada invalida. Digite um numero de " << min << " a " << max << ".\n";
    }
}

// Validando mensagem do arquivo, chamada no procedimento processarRelatorio:
int validarMensagem(const string &bits, string::size_type &indice){
    // Detectar mensagem vazia.
    if(bits.empty()) return mensagemVazia;

    // Verifica se só tem '0' e '1'
    for(size_t i = 0; i < bits.size(); i++){ // size_t tem 64 bits, cobre mensagens maiores
        if (bits[i] != '0' && bits[i] != '1'){
            indice = i + 1;
            return mensagemCaractereInvalido;
        }
    }
    return mensagemValida;
}

// Descarta o '\r' do fim da linha, chamada na função lerArquivo e no procedimento inicializarPrograma:
void removerCRLF(string &linha){
    if(!linha.empty() && linha[linha.size() - 1] == '\r'){ // linha[linha.size() - 1] compara o ultimo caractere com '\r'
        linha.erase(linha.size() - 1); // Se for '\r', apaga.
    }
}

// Abre o arquivo e lê apenas as duas primeiras linhas, chamada no procedimento inicializarPrograma:
bool lerArquivo(const string &nomeArquivo, string &linhaArvore, string &bits){
    ifstream arquivo(nomeArquivo.c_str());
    
    if(!arquivo.is_open()){
        cout << "Erro: nao foi possivel abrir o arquivo." << endl;
        return false;
    }

    linhaArvore = "";
    bits = "";

    // getline não guarda '\n' na string
    getline(arquivo, linhaArvore); // linha 1: árvore
    removerCRLF(linhaArvore); // Descartando o '\r'

    getline(arquivo, bits); // linha 2: mensagem
    removerCRLF(bits);

    // .bad() só vira verdadeiro quando acontece uma falha durante uma leitura.
    if(arquivo.bad()){
        cout << "Erro: nao foi possivel abrir o arquivo." << endl;
        return false;
    }

    arquivo.close();
    return true;
}

// Exibindo os resultados possíveis da construção da árvore, chamada no procedimento processarRelatorio:
void exibirErroArvore(int status){
    switch(status){
        case ArvoreIncompleta:
            cout << "Erro: arvore incompleta." << endl;
            break;

        case ArvoreCaractereExtra:
            cout << "Erro: caracteres sobrando apos a arvore." << endl;

            break;
        case ArvoreUnicoSimbolo:
            cout << "Erro: a arvore precisa ter pelo menos 2 simbolos." << endl;
            break;

        case ArvoreValida:
            break;
    }
}

// Exibindo os resultados possíveis da validação da mensagem, chamada no procedimento processarRelatorio:
void exibirErroMensagem(int status, string::size_type indice){
    switch (status){
        case mensagemVazia:
            cout << "Erro: mensagem vazia." << endl;
            break;
            
        case mensagemCaractereInvalido:
            cout << "Erro: caractere invalido na posicao " << indice << " da mensagem." << endl;
            break;

        case mensagemValida:
            break;
    }
}

// Mostra a mensagem decodificada, número de bits, número de caracteres e a taxa de compressão. Chamada no procedimento processarRelatorio:
void exibirResultado(const string &bits, const string &mensagem){
    string::size_type numBits = bits.size();
    string::size_type numCaracteres = mensagem.size();
    double taxa = 0.0; 

    // 100 * bits / (8 * caracteres), com 2 casas decimais. O espaço ocupado pela descrição da árvore não entra no cálculo
    if(numCaracteres > 0){
        taxa = 100.0 * (double) numBits / (8.0 * (double) numCaracteres);
    }

    cout << "Mensagem: \"" << mensagem << "\"" << endl;
    cout << "Numero de bits = " << numBits << endl;
    cout << "Numero de caracteres = " << numCaracteres << endl;
    cout << "Taxa de compressao = " << fixed << setprecision(2) << taxa << "%" << endl;
}

// Executa uma decodificação completa, chamada no procedimento inicializarPrograma:
void processarRelatorio(ArvorePrefixo &arvore, const string &linhaArvore, const string &bits){
    // string::size_type: tipo que a classe string usa para representar tamanhos e posições dentro de uma string.
    string::size_type indice = 0;  // foi usado pois int pode ser pequeno demais para representar posições de strings muito grandes.

    // Construção e validação da árvore
    int statusArvore = arvore.reconstruir(linhaArvore);
    if(statusArvore != ArvoreValida){
        exibirErroArvore(statusArvore);
        return;
    }

    // Exibindo tabela de codigos:
    arvore.exibirCaminho();

    // Validando mensagem:
    int statusMensagem = validarMensagem(bits, indice);
    if(statusMensagem != mensagemValida){
        exibirErroMensagem(statusMensagem, indice);
        return;
    }

    string mensagem;
    // Decodificando: false = bits acabaram no meio de um código
    if(!arvore.decodificar(bits, mensagem)){
        cout << "Erro: mensagem termina no meio de um codigo." << endl;
        return;
    }

    // Mensagem e estatisticas:
    exibirResultado(bits, mensagem);
}

// E9 - permitir várias decodificações seguidas, com entradas validadas:
void inicializarPrograma(){
    string nomeArquivo, linhaArvore, bits;

    // Pede o nome do arquivo (linha inteira, aceita espaços)
    cout << "\nInforme o nome do arquivo que sera decodificado: ";
    if(!getline(cin, nomeArquivo)){
        cout << endl;
        return;
    }

    removerCRLF(nomeArquivo); // Evita que o programa procure um arquivo com um caractere extra (\r) no nome.
    cout << endl;

    // Lê o arquivo e depois chama função que constrói a árvore, mostra a tabela, decodifica e mostra o resultado:
    if(lerArquivo(nomeArquivo, linhaArvore, bits)){
        ArvorePrefixo arvore;
        processarRelatorio(arvore, linhaArvore, bits);

        // Libera todos os nós da árvore, inclusive os de uma árvore incompleta
        arvore.clear();
    }
    cout << endl;
}

void menu(){
    bool executando = true;

    while(executando){
        cout << "\n=== DECODIFICADOR DA SONDA EXPLORADORA ===" << endl;
        cout << "1 - Decodificar um arquivo" << endl;
        cout << "2 - Encerrar o programa" << endl;

        int entrada = validarInteiro("Escolha: ", 1, 2);

        if(entrada == 1){
            inicializarPrograma();

        }else{
            cout << "\nPrograma encerrado!\n";
            executando = false;
        }
    }
}

int main(){
    menu();

    return 0;
}
