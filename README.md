# Decodificador da Sonda Exploradora
Aplicação de terminal em C++ para reconstruir uma árvore de prefixos e decodificar mensagens binárias armazenadas em arquivos .pre. **Projeto acadêmico em grupo de Estrutura de Dados.**


# Formato do arquivo .pre
O programa lê as duas primeiras linhas do arquivo:
1. A primeira linha descreve a árvore em pré-ordem. O caractere * representa um nó interno; os demais caracteres representam símbolos nas folhas. Em cada nó interno, o ramo esquerdo corresponde ao bit 0 e o ramo direito ao bit 1.
   
3. A segunda linha contém a sequência de bits a decodificar.
Exemplo:
        *ab
        01011
Nesse exemplo, a árvore tem a à esquerda e b à direita. A mensagem decodificada é ababb.

# O que o programa faz
- Lê o caminho do arquivo .pre, inclusive quando o nome contém espaços.
- Reconstrói recursivamente a árvore e detecta árvores incompletas, caracteres extras e árvores com apenas um símbolo.
- Exibe a tabela de códigos das folhas da árvore.
- Valida se a mensagem contém apenas 0 e 1 e informa a posição do primeiro caractere inválido.
- Decodifica os bits e detecta mensagens que terminam no meio de um código.
- Exibe a mensagem, a quantidade de bits, a quantidade de caracteres e uma taxa de compressão estimada. A descrição da árvore não entra nesse cálculo.
- Permite processar vários arquivos em sequência e libera a memória da árvore após cada processamento.
  
O leitor remove \r no fim das linhas para aceitar arquivos com LF ou CRLF. Linhas posteriores à segunda são ignoradas.

# Compilar e executar
É necessário um compilador C++ com suporte a C++98. No terminal, dentro da pasta do projeto:
  g++ -std=c++98 driver.cpp ArvorePrefixo.cpp -o decodificador
  ./decodificador
No Windows:
  g++ -std=c++98 driver.cpp ArvorePrefixo.cpp -o decodificador.exe
  .\decodificador.exe

No menu, escolha a opção 1 e informe o nome ou caminho de um arquivo .pre. Escolha a opção 2 para encerrar.

# Arquivos
- driver.cpp: menu, leitura e validação do arquivo, mensagens de erro e relatório.
- ArvorePrefixo.h: interface da árvore de prefixos.
- ArvorePrefixo.cpp: reconstrução, exibição dos códigos, decodificação e liberação da memória.
  
# Créditos
Trabalho acadêmico em grupo desenvolvido por Nicolly da Silva Pelegrini, Júlia Merschbacher e Victor Hugo Pagotti.
