#include <cstdio>
#include <cstring>
#include <ctime>
#include <algorithm>
#define TamInit 200000
#define TamStr 400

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
    int grauRegular;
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

//DECLARAÇÕES DE FUNÇÕES
void menu();
void liberaVertices(Grafo *g , int tamanho);
void inicializaGrafo(Grafo **gr , int tamanho);
void LiberaGrafo(Grafo **g);
int intRand(int num);
void printGrafo(Grafo *g);
void preencherGrafo(Grafo *g , DadosGrafo *dg);
DadosGrafo* getDadosGrafo();
void conectandoVertices(Grafo *g);
void conectar(Grafo *g, int v1 , int v2 , int peso);
void conectar(Grafo *g, char v1 , char v2 , int peso);
bool inserirVertice(Grafo *g , int c);
int buscarVertice(Grafo *g   , char c);
void lerArquivoDOT(Grafo **g , char *arquivo);
void geraArquivoDOT(Grafo *g);
bool temVizinho(Vertice *v, Vertice *buscado);
bool conectarUM(Grafo *g, int v1 , int v2 , int peso);
bool temVertice(Grafo *g, int dado);
void inserirConectar(Grafo *g , int v1 , int v2 , int peso);
void algoritmoPrim(Grafo **gr , int ind);
void algoritmoKruskal(Grafo **gr);
//FUNÇÕES AUXILIARES
void cleanBuffer(){
    char c;
    while ((c = getchar()) != '\n' && c !=  EOF);
}
void cleanBuffer(char *s , int max){
    int tam =strlen(s) - 1;
    if (s[tam] == '\n') s[tam] = '\0';
    else if (tam == max) cleanBuffer();
}

bool letInt(int &n){
    if (scanf("%d" , &n) != 1)
    {
        cleanBuffer();
        return false;
    }
    cleanBuffer();
    return true;
}

//DECLARAÇÃO DO MAIN
int main()
{
    srand(time(NULL));
    menu();
    return 0;
}

//FUNÇÕES DO CÓDIGO
void menu(){
    int op;
    Grafo *grafo = NULL;
    char arquivo[TamStr];
    inicializaGrafo(&grafo , TamInit);
    do
    {
        for ( int i = 0; i < 30; i++)printf("\n");

        printf("\n=== MENU ===\n");

        printf("\n1-> Renicializar grafo");
        printf("\n2-> Gerar grafo");
        printf("\n3-> Conectar vertices");
        printf("\n4-> Gera Arquivo .DOT");
        printf("\n5-> Ler o Arquivo .DOT");
        printf("\n6-> Mostra tabela do grafo");
        printf("\n7-> Gera PRIM");
        printf("\n8-> Gera KRUSKAL");
        printf("\n0-> sair");
        printf("\nEscolhe: ");
        if (!letInt(op)) op = -1;
        switch (op)
        {
        case 1:
            inicializaGrafo(&grafo, TamInit);
            break;
        case 2:
            preencherGrafo(grafo , getDadosGrafo());
            break;
        case 3:
            conectandoVertices(grafo);
            break;
        case 4:
            geraArquivoDOT(grafo);
            break;
        case 5:
            printf("\n\n Qual arquivo e para ler: ");
            fgets(arquivo, TamStr, stdin);
            cleanBuffer(arquivo, TamStr);
            lerArquivoDOT(&grafo , arquivo);
            break;
        case 6:
            printGrafo(grafo);
            break;
        case 7:
            algoritmoPrim(&grafo, intRand(grafo->qtVertices-1));
            break;
        case 8:
            algoritmoKruskal(&grafo);
            break;
        case 0:
            break;
        default:
            break;
        }
         printf("\n\n\n Precione qualquer teclar para seguir");
        system("pause");
    } while (op != 0);
    LiberaGrafo(&grafo);
}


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
        temp->qtVertices = 0;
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
 
int intRand(int num){
    return (rand() % num);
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

int proximoVerticeIncompleto(Grafo *g , int atual){
    if(g == NULL) return -1;
    int alvo = intRand(g->qtVertices) , init = alvo;
    for (; alvo < g->qtVertices; alvo++)
        if (alvo != atual && !temVizinho(g->ListaVertices[atual] , g->ListaVertices[alvo]) && g->ListaVertices[alvo]->grau < g->grauRegular)
            return alvo;
    alvo = init - 1;
    for (; alvo >= 0 ; alvo--)
        if (alvo != atual && !temVizinho(g->ListaVertices[atual] , g->ListaVertices[alvo]) && g->ListaVertices[alvo]->grau < g->grauRegular)
            return alvo; 
    return -1;
}
 
void preencherGrafo(Grafo *g , DadosGrafo *dg){
    if(g == NULL || dg == NULL)
    {
        if (dg != NULL) delete dg;
        return;
    }
    liberaVertices(g , g->maxVertices);

    int alvo = 0, peso;
    g->direcionado = dg->direcionado;
    g->grauRegular = dg->grauRegular;

    for(int i = 0; i < dg->qtVertices;i++)
        inserirVertice(g, i); 


   if(g->grauRegular > -1)
   {
        for(int i = 0; i < g->qtVertices; i++)
        {
            while (g->ListaVertices[i]->grau < dg->grauRegular && (alvo = proximoVerticeIncompleto(g,i)) >= 0)
            {    
                if (i == alvo)continue;
                peso = intRand(10) + 1;
                conectar(g, i , alvo, peso);
            } 
        }
   }
   else
   {
        int FaltaNV = (dg->qtVertices*(dg->qtVertices-1) * dg->preenchimentoArestas)/(((dg->direcionado)?1:2)*100);
        int line;

        while (FaltaNV > 0)
        {
            line = intRand(g->qtVertices);
            alvo = intRand(g->qtVertices);

            if ( line == alvo)continue;
            
            peso = intRand(10) + 1;

            conectar(g, line , alvo, peso);

            FaltaNV--;
        }
   }
   
    delete dg;
}

DadosGrafo* getDadosGrafo(){
    DadosGrafo *dg = new DadosGrafo;
    char c = ' ';

    do
    {
        printf("\n-> Quantas vertices você quer no grafo(1-%d): " , TamInit);
    } while (!letInt(dg->qtVertices)|| dg->qtVertices < 1 || dg->qtVertices > TamInit);

    do
        {
            printf("\n-> Direcionado(S/N): ");
            scanf("%c" , &c);
            cleanBuffer();
            if(c >='a')  c = c - 32;

    } while(c != 'S' && c != 'N');
    if(c == 'S') dg->direcionado = true;
    else  dg->direcionado = false;

    do{
        printf("\n-> O grafo e regular(S/N): ");
        scanf("%c" , &c);
        cleanBuffer();
        if(c >='a')  c = c - 32;

    } while(c != 'S' && c != 'N');

    if (c == 'S')
    {
        do
        {
            printf("\n-> Qual o Grau regular(1-%d): " , dg->qtVertices-1);
        } while (!letInt(dg->grauRegular)|| dg->grauRegular < 1 || dg->grauRegular > (dg->qtVertices - 1));
    }
    else
    {
        do
        {
            printf("\n-> Porcentagen das arestas preenchidas(1-100): ");
        } while ( !letInt(dg->preenchimentoArestas) || dg->preenchimentoArestas > 100 || dg->preenchimentoArestas < 1);
    }
    return dg;
}

void conectandoVertices(Grafo *g){
    if (g == NULL || g->qtVertices == 0)
        return;
    int v1 , v2 , peso;
    printGrafo(g);
    do{
        printf("\n\n -> Digite o inde do primeiro vertice (1-%d): " , g->qtVertices);
    } while (!letInt(v1) || v1 > g->qtVertices || v1 < 1);
    do{
        printf("\n\n -> Digite o inde do segundo vertice(1-%d): " , g->qtVertices);
    } while (!letInt(v2) || v2 > g->qtVertices || v2 < 1);
    do{
        printf("\n\n -> Distancia entre eles(1-10): ");
    } while (!letInt(peso) || peso > 10 || peso < 1);
    v1--;
    v2--;
    conectar(g, v1, v2 , peso);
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

void conectar(Grafo *g, char v1 , char v2 , int peso){
    int nv1 = buscarVertice(g , v1), nv2 = buscarVertice(g,v2);
    if(nv1 != -1 && nv2 != -1) conectar(g, nv1, nv2 , peso);
}

bool temVertice(Grafo *g, int dado) {
    if (g == NULL || g->qtVertices == 0 || dado >= g->maxVertices) return false;
    return (g->ListaVertices[dado] != NULL)?true:false; 
}

bool inserirVertice(Grafo *g , int i){
    if (g == NULL || i >= g->maxVertices || g->qtVertices >= g->maxVertices || temVertice(g, i))
        return false;
    g->ListaVertices[i] =  new Vertice;
    g->ListaVertices[i]->dado = i;
    g->qtVertices++;
    return true;
}

int buscarVertice(Grafo *g , char c){
    if (g == NULL || g->qtVertices == 0) return -1;
    for (int i = 0; i < g->qtVertices; i++)
        if ( g->ListaVertices[i] != NULL && g->ListaVertices[i]->dado == c)
            return i;
    return -1;
}

void inserirConectar(Grafo *g , int v1 , int v2 , int peso){
    if(!temVertice(g , v1) && !inserirVertice(g, v1)) return;
    if(!temVertice(g , v2) && !inserirVertice(g, v2)) return;
    conectar(g, v1, v2, peso);
}

void geraArquivoDOT(Grafo *g){
    if(g == NULL)
    {
        printf("\n\n [ERRO] -  Grafo não incializado");
        return;
    }
    FILE *arq = fopen("Meugrafo.dot" , "w");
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

void algoritmoPrim(Grafo **gr , int ind){
    if(*gr == NULL || (*gr)->direcionado || (*gr)->qtVertices == 0 || ind >= (*gr)->maxVertices || (*gr)->ListaVertices[ind] == NULL) return; 
    Grafo *g = *gr, *novoGrafo = NULL;
    inicializaGrafo(&novoGrafo, g->maxVertices);
    Vizinho *min , *atual;
    Vertice *paiMin;
    int concluido = 1  ;
    int *listaConcluidos = new int[g->maxVertices];
    int *listaAdicionados = new int[g->maxVertices];
    for (int i = 0; i < g->maxVertices; i++) listaAdicionados[i] = -1;
    listaConcluidos[0] = ind;
    listaAdicionados[ind] = ind;
    while (concluido < g->qtVertices)
    {
        min = NULL;
        for (int i = 0; i < concluido; i++)
        {  
            atual = g->ListaVertices[listaConcluidos[i]]->comecoVizinho;
            while (atual != NULL)
            {
                if (min == NULL || min->peso > atual->peso)
                {
                    if (listaAdicionados[atual->vizinho->dado] == -1)
                    {
                        paiMin = g->ListaVertices[listaConcluidos[i]];
                        min = atual;
                    }
                }
                atual = atual->prox;
            }
        }

        if (min != NULL)
        {
            listaAdicionados[min->vizinho->dado] = min->vizinho->dado;
            listaConcluidos[concluido] = min->vizinho->dado;
            concluido++;
            inserirConectar(novoGrafo, paiMin->dado, min->vizinho->dado, min->peso);
        }
    }
    delete []listaAdicionados;
    delete []listaConcluidos;
    LiberaGrafo(&g);
    *gr = novoGrafo;
}

bool menosPesado(Vizinho *a , Vizinho *b){
    return a->peso < b->peso;
}

void algoritmoKruskal(Grafo **gr){
    if(*gr == NULL || (*gr)->direcionado || (*gr)->qtVertices == 0) return; 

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
