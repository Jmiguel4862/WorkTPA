#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>
#include <climits>
#define TamInit 200000

struct Vertice;
struct Vizinho;


struct Vertice{
    int dado;
    int grau = 0;
    int qtVizinhos = 0;
    bool pintado = false;
    Vizinho *comecoVizinho = NULL;
    Vizinho *finalVizinho = NULL;

};
struct Vizinho
{
    int peso;
    Vertice *pai;
    Vertice *vizinho = NULL;
    Vizinho *prox = NULL;
};

struct Grafo{
    Vertice **ListaVertices = NULL;
    bool direcionado = false;
    int qtVertices = 0;
    int maxVertices;
};

//DECLARAÇÕES DE FUNÇÕES
void liberaVertices(Grafo *g , int tamanho);
void inicializaGrafo(Grafo **gr , int tamanho);
void LiberaGrafo(Grafo **g);
bool temVizinho(Vertice *v, Vertice *buscado);
bool conectarUM(Grafo *g, int v1 , int v2 , int peso);
void conectar(Grafo *g, int v1 , int v2 , int peso);
bool inserirVertice(Grafo *g , int c);
void lerArquivoDOT(Grafo **g , char*arquivo);
bool temVertice(Grafo *g, int dado);
Vizinho *menorVizinho(Vertice *raiz);
void geraArquivoDOT(Grafo *g , char *dot);
int algoritoDijkstra( Grafo *g, int a , int b, int **disntanciaMinima);

int main()
{
    Grafo *grafo = NULL;
    int *minDist = NULL;
    int maxMinDist;
    char arquivo[] = "g01_mini.dot" , dot[] = "menorcaminho";
    inicializaGrafo(&grafo , TamInit);
    lerArquivoDOT(&grafo , arquivo);
    maxMinDist = algoritoDijkstra(grafo, 1, 0 , &minDist);
    for (int i = 0; i < maxMinDist; i++)
    {
        printf("\n\n %d" , grafo->ListaVertices[minDist[i]]->dado);
        grafo->ListaVertices[minDist[i]]->pintado = true;
    }
    
    geraArquivoDOT(grafo, dot);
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

bool temVizinho(Vertice *v, Vertice *buscado){
    if(v == NULL || buscado == NULL)
        return false;
    Vizinho *atual = v->comecoVizinho;
    while (atual != NULL)
    {
        if (atual->vizinho == buscado)
            return true;    
        atual = atual->prox;
    }
    return false;
}
 
bool conectarUM(Grafo *g, int v1 , int v2 , int peso){
    if(temVizinho(g->ListaVertices[v1], g->ListaVertices[v2]) )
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

void geraArquivoDOT(Grafo *g , char *dot){
    if(g == NULL)
    {
        printf("\n\n [ERRO] -  Grafo não incializado");
        return;
    }
    strcat(dot, ".dot");
    FILE *arq = fopen(dot , "w");
    Vizinho *atual;
    char pintar[]= ", color=\"#FF0000\"";

    if (arq == NULL)return;
    if(g->direcionado) fprintf( arq,"digraph MeuGrafo {\n");
    else fprintf( arq,"graph MeuGrafo {\n");
    for(int i = 0; i < g->maxVertices; i++)
    {
        if (g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            while (atual != NULL)
            {
                if(g->direcionado)
                {
                    fprintf(arq, "  %d -> %d [weight=%d, label =\"%d\"%s];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso , (g->ListaVertices[i]->pintado)?pintar:""); 
                }
                else 
                {
                    if(atual->vizinho->dado > i)
                        fprintf(arq, "  %d -- %d [weight=%d, label =\"%d\"%s];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso , (g->ListaVertices[i]->pintado)?pintar:""); 
                }
                atual = atual->prox;
            }      
        }
    }
                
    fprintf(arq , "\n}");
    fclose(arq);
}

int algoritoDijkstra( Grafo *g, int a , int b , int **disntanciaMinima){
    if (g == NULL || a >= g->maxVertices || b >= g->maxVertices || g->ListaVertices[a] == NULL || g->ListaVertices[b] == NULL || a == b) 
    return 0;
    char *situacao = new char[g->maxVertices];
    int *distancia = new int [g->maxVertices];
    int *disntanciaMinimaDesc = NULL;
    Vertice **origem = new Vertice*[g->maxVertices];
    Vertice *atualVertice = g->ListaVertices[a] , *destinoVertice = g->ListaVertices[b];
    Vizinho *atualVizinho = NULL;

    for (int i = 0; i < g->maxVertices; i++)
    {
        situacao[i] = 'n';
        distancia[i] = INT_MAX;
        origem[i] = NULL;
    }
    
    distancia[a] = 0;
    while (atualVertice != destinoVertice)
    {
        int indVizinho , prox = -1, indAtual,  min =INT_MAX;
        indAtual = atualVertice->dado;
        situacao[indAtual] = 'a';
        atualVizinho = atualVertice->comecoVizinho;

        while (atualVizinho != NULL)
        {
            indVizinho = atualVizinho->vizinho->dado;
            if(situacao[indVizinho] == 'n' && (distancia[indAtual] + atualVizinho->peso)  < distancia[indVizinho])
            {
                origem[indVizinho] = atualVertice;
                distancia[indVizinho] = distancia[indAtual] + atualVizinho->peso;
            }
            atualVizinho = atualVizinho->prox;
        }
    
        for (int i = 0; i < g->maxVertices; i++)
            if (situacao[i] == 'n' && distancia[i] < min)
            {
                min = distancia[i];
                prox = i;
            }
        if (prox == -1) break;

        situacao[indAtual] =  'v';
        atualVertice = g->ListaVertices[prox];
    }
    int i = 0 , j = 0;
    if(atualVertice == destinoVertice) 
    {
        disntanciaMinimaDesc =  new int[g->qtVertices];
    
        while (origem[atualVertice->dado] != NULL){
            disntanciaMinimaDesc[i] = atualVertice->dado;
            i++;
            atualVertice =  origem[atualVertice->dado];
        }
        disntanciaMinimaDesc[i++] = a;
        *disntanciaMinima = new int[i];
        while (i > 0)
            (*disntanciaMinima)[j++] = disntanciaMinimaDesc[--i];
    }
    
    if(disntanciaMinimaDesc != NULL) delete []disntanciaMinimaDesc;
    delete []origem;
    delete []distancia;
    delete [] situacao;

    return j;
}