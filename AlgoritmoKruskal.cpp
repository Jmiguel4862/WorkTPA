#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>
#define TamInit 200000

struct Vertice;
struct Vizinho;


struct Vertice{
    int dado;
    int grau = 0;
    int qtVizinhos = 0;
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
void printGrafo(Grafo *g);
Vizinho *menorVizinho(Vertice *raiz);
void algoritmoKruskal(Grafo **g);
void geraArquivoDOT(Grafo *g , char *dot);

int main()
{
    Grafo *grafo = NULL;
    clock_t inicio, fim;
    double time;
    char arquivo[] = "g05_muito_grande.dot" , dot[] = "kruskal";
    inicializaGrafo(&grafo , TamInit);
    printf("\n\n arquivo lido: %s\n\n" , arquivo);
    lerArquivoDOT(&grafo , arquivo);
    inicio = clock();
    algoritmoKruskal(&grafo);
    fim = clock();
    time = (double)(fim - inicio)/CLOCKS_PER_SEC;
    printf("\n\nTempo de execução do algoritimo do codigo: %lf segundos ou  %lf minutos" , time, time/60 );
    printf("\n\n%d" , grafo->qtVertices);
    geraArquivoDOT(grafo , dot);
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
    g->ListaVertices[v1]->qtVizinhos++;
    if (g->direcionado)
    {
        g->ListaVertices[v2]->grau++;
        g->ListaVertices[v2]->qtVizinhos++;
    }
    return true;
}

void conectar(Grafo *g, int v1 , int v2 , int peso){
    conectarUM(g, v1, v2, peso);
    if(!g->direcionado)
        conectarUM(g, v2, v1, peso );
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

void geraArquivoDOT(Grafo *g , char *dot){
    if(g == NULL)
    {
        printf("\n\n [ERRO] -  Grafo não incializado");
        return;
    }
    strcat(dot, ".dot");
    FILE *arq = fopen(dot , "w");
    Vizinho *atual;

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
                    fprintf(arq, "  %d -> %d [weight=%d, label =\"%d\"];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso); 
                }
                else 
                {
                    if(atual->vizinho->dado > i)
                        fprintf(arq, "  %d -- %d [weight=%d, label =\"%d\"];\n", g->ListaVertices[i]->dado, atual->vizinho->dado, atual->peso, atual->peso); 
                }
                atual = atual->prox;
            }      
        }
    }
                
    fprintf(arq , "\n}");
    fclose(arq);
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
        else if(sscanf(line , "  %d -> %d [weight=%d, label =\"%d\"];" , &v1 , &v2, &peso, &num) == 4)
        {
            inserirConectar(*g, v1, v2, peso);
        }
        else if(sscanf(line , "  %d -- %d [weight=%d, label =\"%d\"];" , &v1 , &v2, &peso, &num) == 4)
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

bool menosPesado(Vizinho *a , Vizinho *b){
    return a->peso < b->peso;
}


void algoritmoKruskal(Grafo **gr){
    if(*gr == NULL || (*gr)->qtVertices == 0) return; 

    Grafo *g = *gr, *novoGrafo = NULL;
    Vizinho **vizinhos , *atual;
    int *vertices = new int[g->maxVertices];
    int ind = 0, proxSubGrafo = 0 , qtSubGrafo = 0 , v1 , v2;
    unsigned int maxArestas = 0;
    inicializaGrafo(&novoGrafo, g->maxVertices);
    for (int i = 0; i < g->maxVertices; i++)
        if (g->ListaVertices[i] != NULL)
            maxArestas += g->ListaVertices[i]->qtVizinhos;
    
    vizinhos = new Vizinho*[maxArestas];

    for (int i = 0; i < g->maxVertices; i++)
    { 
        if (g->ListaVertices[i] != NULL)
        {
            atual = g->ListaVertices[i]->comecoVizinho;
            while (atual != NULL)
            {
                vizinhos[ind] = atual;
                ind++;
                atual = atual->prox;
            }
        }
        vertices[i] = -1;
    }
    ind = 0;
    std:: sort(vizinhos , vizinhos + maxArestas, menosPesado);
    while (ind < maxArestas && (novoGrafo->qtVertices < g->qtVertices || qtSubGrafo > 1))
    {
        v1 = vizinhos[ind]->pai->dado;
        v2 = vizinhos[ind]->vizinho->dado;
        if (vertices[v1] == -1 || vertices[v2] == -1)
        {
            if (vertices[v1] == -1 && vertices[v2] == -1)
            {
                vertices[v1] = proxSubGrafo;
                vertices[v2] = proxSubGrafo;
                proxSubGrafo++;
                qtSubGrafo++;
            }
            else if (vertices[v1] == -1)
            {
                vertices[v1] = vertices[v2];
            }
            else
            {
                vertices[v2] = vertices[v1];
            }
            inserirConectar(novoGrafo , v1 , v2 , vizinhos[ind]->peso);
        }
        else if (vertices[v1] != vertices[v2])
        {
            int ref;
            if (vertices[v1] < vertices[v2])
            {
                ref = vertices[v2];
                for (int i = 0; i < novoGrafo->maxVertices; i++)
                    if(vertices[i] == ref) vertices[i] = vertices[v1];
            }
            else if(vertices[v1] > vertices[v2])
            {
                ref = vertices[v1];
                for (int i = 0; i < novoGrafo->maxVertices; i++)
                    if(vertices[i] == ref) vertices[i] = vertices[v2];
            }
            conectar(novoGrafo , v1 , v2 , vizinhos[ind]->peso);
            qtSubGrafo--;
        }
        ind ++;
    }
    delete []vertices;
    delete []vizinhos;
    LiberaGrafo(&g);
    *gr = novoGrafo;
}


