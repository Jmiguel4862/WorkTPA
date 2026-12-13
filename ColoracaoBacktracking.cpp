#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>
#include <climits>
#define TamInit 1000

struct Vertice;
struct Vizinho;


struct Vertice{
    int dado;
    int grau = 0;
    int qtVizinhos = 0;
    bool pintado = false;
    int cor;
    Vizinho *comecoVizinho = NULL;
    Vizinho *finalVizinho = NULL;

};
struct Vizinho
{
    int peso;
    bool pintado = false;
    Vertice *pai;
    Vertice *vizinho = NULL;
    Vizinho *prox = NULL;
};

struct Grafo{
    Vertice **ListaVertices = NULL;
    bool direcionado = false;
    int grauRegular = -1;
    int qtVertices = 0;
    int maxVertices;
};

struct DadosGrafo
{
    int qtVertices;
    int grauRegular = -1;
    bool direcionado;
    int preenchimentoArestas;
};

void liberaVertices(Grafo *g , int tamanho);
void inicializaGrafo(Grafo **gr , int tamanho);
void LiberaGrafo(Grafo **g);
Vizinho * temVizinho(Vertice *v, Vertice *buscado);
bool conectarUM(Grafo *g, int v1 , int v2 , int peso);
void conectar(Grafo *g, int v1 , int v2 , int peso);
bool inserirVertice(Grafo *g , int c);
void lerArquivoDOT(Grafo **g , char*arquivo);
bool temVertice(Grafo *g, int dado);
void geraArquivoDOT(Grafo *g);
void printGrafo(Grafo *g);
void backtracking(Grafo *g,int *cores, int *minColor, int k = 0, int mColor = 0);

//DECLARAÇÕES DE FUNÇÕES
int main()
{
    Grafo *grafo = NULL;
    clock_t inicio, fim;
    double time;
    char arquivo[] = "g03_medio.dot";

    inicializaGrafo(&grafo , TamInit);

    printf("\nBacktracking\n"); 
    printf("\n\n Lendo arquivo: %s\n" , arquivo);
    lerArquivoDOT(&grafo , arquivo);

    int cores[grafo->qtVertices];
    int numCores = INT_MAX;
    for(int i = 0; i < grafo->qtVertices;i++) cores[i] = -1;

    inicio = clock();
    backtracking(grafo,cores , &numCores);
    fim = clock();
    geraArquivoDOT(grafo);
    time = (double)(fim - inicio)/CLOCKS_PER_SEC;

    printf("\n\n Quantidade de cores: %d", numCores);
    printf("\nTempo de execução do algoritimo do codigo: %lf segundos ou  %lf minutos" , time, time/60 );
    LiberaGrafo(&grafo);
    
    return 0;
}

//FUNÇÕES 
void liberaVertices(Grafo *g , int tamanho){
    Vizinho *del, *atual;
    for(int i  = 0; i < g->maxVertices;i++)
    {
        if(g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            while (atual != NULL)
            {
                del = atual;
                atual = atual->prox;
                delete del;
            }
            delete g->ListaVertices[i];
            g->ListaVertices[i] = NULL;
        }
    }
    g->maxVertices = tamanho;
}

void inicializaGrafo(Grafo **gr , int tamanho){
    if (*gr == NULL)
    {
        Grafo *temp;
        *gr = new Grafo;
        temp = *gr;
        temp->ListaVertices = new Vertice*[tamanho];
        for(int i = 0; i < tamanho;i++) temp->ListaVertices[i] = NULL;
        temp->maxVertices = tamanho;
    }
    else
    {
        liberaVertices(*gr , tamanho);
    }
}

void LiberaGrafo(Grafo **g){
    if(*g ==  NULL) return; 
    liberaVertices(*g , (*g)->maxVertices);
    delete [](*g)->ListaVertices;
    delete *g;
    *g =  NULL; 
}

void printGrafo(Grafo *g){
    if(g == NULL || g->qtVertices == 0)
    {
        printf("\n\n-> Grafo Vazio ou inesitente.\n\n");
        return;
    }
    Vizinho *atual;
    printf("\n\nAPRESENTAÇÃO DOS DADOS DO GRAFO\n");
    for(int i = 0; i < g->maxVertices; i++)
        if(g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            printf("\n %d) Vertice: %d -- Seus Vizinhos: " ,i+1, g->ListaVertices[i]->dado);
            while (atual != NULL)
            {
                printf("-> %d distancia: %d " , atual->vizinho->dado, atual->peso);
                atual = atual->prox;
            }
        }
}

Vizinho* temVizinho(Vertice *v, Vertice *buscado){
    if(v == NULL || buscado == NULL)
        return NULL;
    Vizinho *atual = v->comecoVizinho;
    while (atual != NULL)
    {
        if (atual->vizinho == buscado)
            return atual;    
        atual = atual->prox;
    }
    return NULL;
}
 
bool conectarUM(Grafo *g, int v1 , int v2 , int peso){
    if(temVizinho(g->ListaVertices[v1], g->ListaVertices[v2]) != NULL)
        return false;
    Vizinho *atual = g->ListaVertices[v1]->comecoVizinho , *novo = new Vizinho;
    Vertice *vizinho = g->ListaVertices[v2];
    novo->peso = peso;
    novo->vizinho = vizinho;
    novo->pai = g->ListaVertices[v1];
    if (atual == NULL)
    {
        g->ListaVertices[v1]->comecoVizinho = novo;
        g->ListaVertices[v1]->finalVizinho= novo;
    }
    else
    {
        g->ListaVertices[v1]->finalVizinho->prox = novo;
        g->ListaVertices[v1]->finalVizinho = novo;
    }
    g->ListaVertices[v1]->grau++;
    g->ListaVertices[v2]->grau++;
    g->ListaVertices[v1]->qtVizinhos++;
    return true;
}

void conectar(Grafo *g, int v1 , int v2 , int peso){
    conectarUM(g, v1, v2, peso);
    if(!g->direcionado)
        if(conectarUM(g, v2, v1, peso))
        {
            g->ListaVertices[v1]->grau--;
            g->ListaVertices[v2]->grau--;
        }
}

void inserirConectar(Grafo *g , int v1 , int v2 , int peso){
    if(!temVertice(g , v1) && !inserirVertice(g, v1)) return;
    if(!temVertice(g , v2) && !inserirVertice(g, v2)) return;
    conectar(g, v1, v2, peso);
}

bool inserirVertice(Grafo *g , int i){
    if (g == NULL || i >= g->maxVertices || g->qtVertices >= g->maxVertices || temVertice(g, i))
        return false;
    g->ListaVertices[i] =  new Vertice;
    g->ListaVertices[i]->dado = i;
    g->ListaVertices[i]->cor = i;
    g->qtVertices++;
    return true;
}

void lerArquivoDOT(Grafo **g , char*arquivo){
    if(*g == NULL) return;
    FILE *arq = fopen(arquivo, "r");
    if (arq ==  NULL)
    {
        printf("\n\n\n ERRO AO ABRIR O ARQUIVO !!!");
        return;
    }
    inicializaGrafo(g , (*g)->maxVertices);
    char line[400];
    char primeiraLinha[200];
    int peso , num , v1 , v2;
    while(fgets(line , 400 , arq) != NULL && strcmp(line, "}\n") != 0)
    {
        if(sscanf(line , "graph %[^ ] {" , primeiraLinha ) == 1)
        {
            (*g)->direcionado = false;
        }
        else if (sscanf(line , "digraph %[^ ] {" , primeiraLinha ) == 1)
        {
            (*g)->direcionado = true;
        }     
        else if(sscanf(line , "  %d -> %d [weight=%d, label=\"%d\"];" , &v1 , &v2, &peso, &num) == 4)
        {
            inserirConectar(*g, v1, v2, peso);
        }
        else if(sscanf(line , "  %d -- %d [weight=%d, label=\"%d\"];" , &v1 , &v2, &peso, &num) == 4)
        {
            inserirConectar(*g , v1 , v2 , peso);
        }
    }
    printf("\n\n !!! Aquivo Lido com sucesso\n\n");
    fclose(arq);
}

bool temVertice(Grafo *g, int dado) {
    if (g == NULL || g->qtVertices == 0 || dado >= g->maxVertices) return false;
    return (g->ListaVertices[dado] != NULL)?true:false; 
}

void geraArquivoDOT(Grafo *g){
if(g == NULL)
{
        printf("\n\n [ERRO] -  Grafo não incializado");
        return;
    }
    FILE *arq = fopen("Meugrafo.dot" , "w");// Abrir arquivo em modo de escrita
    if (arq == NULL)return;
    
    Vizinho *atual;
    char pintar[50];// Strings para pintar os caminhos
    unsigned int h1, h2, h3;

    if(g->direcionado) fprintf( arq,"digraph MeuGrafo {\n");
    else fprintf( arq,"graph MeuGrafo {\n");
    fprintf( arq,"  node [style=filled];\n");

    for(int i = 0; i < g->maxVertices; i++)// pinta os vertices que fazem parte do caminho
        if (g->ListaVertices[i] != NULL)
        {
            if (g->ListaVertices[i]->cor > -1)
            {
               h1 = 353 * (g->ListaVertices[i]->cor+1) % 256;
               h2 = 457 * (g->ListaVertices[i]->cor +1) % 256;
               h3 = 191 * (g->ListaVertices[i]->cor +1) % 256;
               snprintf(pintar,50,"[fillcolor = \"#%02X%02X%02X\"]",h1, h2, h3);
            }
            else 
            {
                strcpy(pintar, "");
            }
            fprintf( arq, "  %d %s;\n" , g->ListaVertices[i]->dado, pintar);
        }    


    strcpy(pintar , ", color=\"#FF0000\"");// Primeiro modo e para apenas pintas os conexões que fazem parte do caminho.
    for(int i = 0; i < g->maxVertices; i++)
    {
        if (g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            while (atual != NULL)
            {
                if(g->direcionado)
                {
                    fprintf(arq, "  %d -> %d [weight=%d, label =\"%d\"%s];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso , (atual->pintado)?pintar:""); 
                }
                else 
                {
                    if(atual->vizinho->dado > i)
                        fprintf(arq, "  %d -- %d [weight=%d, label =\"%d\"%s];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso , (atual->pintado)?pintar:""); 
                }
                atual = atual->prox;
            }      
        }
    }
                
    fprintf(arq , "\n}");
    fclose(arq);
}

void backtracking(Grafo *g,int *cores, int *minColor,int k , int mColor){

    /*
    VALIDAÇÃO SE E POSSIVEL FAZER A RECURSÃO
        1 CONDIÇÃO: verifica se a coloração ja atingiu a menor numero de cores nesta recursão, se ja ele ja corta aqui 
        serve como poda para tentar deixa o codigo mais rapido

        2, 3, 4 CONDIÇÃO: Servem para verifica se o as condições são validas
    */
    if ( mColor >= *minColor || g == NULL || cores == NULL || g->qtVertices == 0 )
        return;
    //CODIÇÃO DE PARADA - verifica se  k (vetetices colorido) e igual qtVertices
    else if (k == g->qtVertices)
    {
        // Atribui a nomero de colores usado nessa coloração"*int" para colorir os vertices
        *minColor = mColor;
        // Colori o grafo com as devidas cores encontradas
        for (int i = 0; i < g->qtVertices; i++)
            g->ListaVertices[i]->cor = cores[i];
        return;
    }
    //v = Primeiro vertice não colorido encontrado na lista de cores
    int v = -1;
    Vizinho *atual;
    //disponivel = Marcas quantas cores temos disponiveis, +1 caso seja necessario escolher uma nova cor.
    bool disponivel[mColor+1];
    for (int i = 0; i < (mColor+1); i++)disponivel[i] = true;// inicializa todos como true

    // Encontra o primeiro vertice sem cor na lista
    for(int i = 0; i < g->qtVertices;i++) 
        if (cores[i] == -1)
        {
            v = i;
            break;
        }
    
    atual = g->ListaVertices[v]->comecoVizinho;

    //Busca na vizinhança do vertices verifica se seus vizinhos tem quer se tiver aloca no array de cores que esta cor esta indisponivel 'false'
    while (atual != NULL)
    {
        if(cores[atual->vizinho->dado] != -1) 
            disponivel[cores[atual->vizinho->dado]] = false;
        atual = atual->prox;
    }

    // Busca a primeira cor disponivel no array
    for(int i = 0; i < (mColor + 1);  i++)
        if (disponivel[i] == true)
        {
            cores[v] = i;// marca a cor disponivel
            //chama recursivamente, verificando se a cor do vestice e um cor que ainda não foi usada ou se foi uma cor ja existente 
            backtracking(g, cores , minColor, k+1 ,(i == mColor)? (i+1):mColor);
            cores[v] = -1;//volta a -1
            // testa todas as cores disponiveis para o vestice atual.
        }
}