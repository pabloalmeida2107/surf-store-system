// A senha do administrador e 21072005
// da pra testar se o produto realmente foi tirado da pilha ou da lista pedindo pra imipriimir nas funções do administrador
// para simular uma compra e imprimir a lista de produtos vai no usuario cliente
// mesma coisa pra simular a entrega dos itens, só escolher o usuário do entregador(mas primeiro tem que fazer a compra como cliente)
#include <stdio.h>
#include <stdlib.h>

#define SENHA_ADMIN 21072005

#define max_leash 25
#define max_parafina 50
#define max_deck 5
#define max_quilhas 10

typedef enum {

    LEASH,
    PARAFINA,
    QUILHAS,
    DECKS,
    AUXILIAR,
    TIPO_INVALIDO
}tipoproduto;

typedef struct produtos_na_caixa{

    int codigo_produto;
    struct produtos_na_caixa *prox;

}produtos_na_caixa;

typedef struct caixa{

    int qtd_produtos;
    int codigo_caixa; 
    produtos_na_caixa *inicio;
    produtos_na_caixa *fim;
    struct caixa *prox;

}caixa;

typedef struct pilha{

    caixa *topo;
    int tam;
    tipoproduto tipo;
    
}pilha;

typedef struct dados_pedido{
    
    int codigo;
    tipoproduto tipo;
    char desc[100];
    float preco;
    
    char cep[20];
    char nome_do_cliente[50];
    char cpf[20];
    char nome_da_rua[50];
    int num_casa;
    char complemento[100];
    struct dados_pedido *prox;

}dados_pedido;

dados_pedido *inicio_fila = NULL;
dados_pedido *fim_fila= NULL;  
int qtd_pedidos = 0;

typedef struct NO{
    
    int codigo;
    tipoproduto tipo;
    char desc[100];
    float preco;
    struct NO *prox;
    struct NO *ant;
    
}NO;

NO *inicio = NULL;
NO *fim = NULL;


int menu_cliente() {
    int opcao;
    printf("\n--- MENU CLIENTE---\n");

    printf("0 - Sair do menu\n");
    printf("1 - Vizualizar produtos\n");
    printf("2 - Realizacao da compra\n");
   
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    return opcao;
}
int menu_inicial() {
    int num_usuario;
    printf("-------- Bem vindo(a) a loja de surf --------\n\n\n");
    printf("------ DIGITE O NUMERO DO SEU USUARIO ------\n");
    printf("0- Sair do sistema\n");
    printf("1- Cliente\n");
    printf("2- Administrador\n");
    printf("3- Entregador\n\n");
    printf("Digite o numero aqui: ");
    scanf("%d", &num_usuario);
    return num_usuario;
}


int menu_adm() {
    int opcao;
    printf("\n--- MENU ADMINISTRADOR---\n");
    printf("0 - Sair do menu\n");
    printf("1 - Vizualizar lista de produtos\n");
    printf("2 - Vizualizar produtos por pilha\n");
    printf("3 - Adicionar Produto na Pilha\n");
    printf("4 - Adicionar Produto na Lista\n");
   
    printf("Escolha uma opcao: ");
    scanf("%d", &opcao);
    return opcao;
}

tipoproduto escolha_de_tipos() {
    while(1){
        int opcao;
        printf("\n--- ESCOLHA O TIPO ---\n");
        printf("1 - Leash\n");
        printf("2 - Parafina\n");
        printf("3 - Quilha\n");
        printf("4 - Deck Antiderrapante\n");
    
        printf("Digite o numero da sua opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            
            return LEASH;
            
            break;
        case 2:
            
            return  PARAFINA;
            
            break;
        case 3:
            
            return QUILHAS;
            
            break;
        case 4:
            
            return DECKS;
            
            break;
                    
        
        default:
            printf("xxxxx ESSE TIPO NAO EXISTE xxxxx\n");
            
            break;
        }
    }    

    
}

void add(int codigo,tipoproduto tipo,char *desc,float preco){

    NO *novo = malloc(sizeof(NO));
    novo->codigo = codigo;
    novo->tipo = tipo;
    strcpy(novo->desc, desc);
    novo->preco = preco;
    novo->prox = NULL;
    novo->ant = NULL;

    if(inicio == NULL){

        inicio = novo;
        fim = novo;
    }else if(novo->preco < inicio->preco){

        novo->prox = inicio;
        inicio->ant = novo;
        inicio = novo;
    }else if(novo->preco > fim->preco){

        novo->ant = fim;
        fim->prox = novo;
        fim = novo;
    }else{

        NO *aux = inicio;

        while (aux->prox->preco < novo->preco){

            aux = aux->prox;
            
        }

        novo->ant = aux;
        novo->prox = aux->prox;
        aux->prox->ant = novo;
        aux->prox = novo;
    }

}


const char* tipo_para_string(tipoproduto tipo) {
    switch (tipo) {
        case LEASH: return "Leash";
        case PARAFINA: return "Parafina";
        case QUILHAS: return "Quilhas";
        case DECKS: return "Decks";
        case AUXILIAR: return "Auxiliar";
        default: return "Tipo Invalido";
    }
}


int limite_pilha(tipoproduto tipo){

    switch (tipo)
    {
    case LEASH:
        
        return max_leash;
        
        break;
    case PARAFINA:
        
        return max_parafina;
        
        break;
    case QUILHAS:
        
        return max_quilhas;
        
        break;
    case DECKS:
        
        return max_deck;
        
        break;
                
    
    default:
        return -1;
        break;
    }


}

void add_na_lista(caixa *c,int codigo_produto){

    produtos_na_caixa *novo = malloc(sizeof(produtos_na_caixa));
    novo->codigo_produto = codigo_produto;
    novo->prox = NULL;
    c->inicio = novo;
    c->fim = novo;

}


caixa *construtor_caixa(int codigo_produto){

    static int contador_caixa = 1000;

    caixa *c = malloc(sizeof(caixa));
    c->codigo_caixa = contador_caixa ++;
    c->prox = NULL;
    c->qtd_produtos = 1;
    add_na_lista(c, codigo_produto);

    return c;
}

pilha *construtor_pilha(tipoproduto tipo){

    pilha *p = malloc(sizeof(pilha));
    p->topo = NULL;
    p->tam = 0;
    p->tipo = tipo;
    

    return p;
}

void imprimir_produtos(){

    NO *aux = inicio;

    printf("-------- PRODUTOS NA LISTA ---------\n");
    while (aux != NULL){

        printf("CODIGO DO PRODUTO: %d\n", aux->codigo);
        // printf("TIPO o DO PRODUTO: %s\n", aux->tipo);
        printf("DESCRICAO DO PRODUTO: %s\n", aux->desc);
        printf("PRECO DO PRODUTO: %.2f\n\n", aux->preco);     
        aux = aux->prox;
    }
}
int buscar_produtos_lista(int codigo){

    NO *aux = inicio;

    while (aux != NULL){               
        if(aux->codigo == codigo){
            return 1;
        }
        aux = aux->prox;
    }

    return 0;
}

void criar_pedido(NO *dados_produto, char *nome_do_cliente, char *cpf, char *nome_da_rua, int num_casa, char *complemento, char *cep){

    dados_pedido *pedido = malloc(sizeof(dados_pedido));
    pedido->codigo = dados_produto->codigo;
    strcpy(pedido->desc, dados_produto->desc);
    strcpy(pedido->cep, cep);
    pedido->tipo = dados_produto->tipo;
    pedido->preco = dados_produto->preco;
    strcpy(pedido->nome_do_cliente, nome_do_cliente);
    strcpy(pedido->nome_da_rua, nome_da_rua);
    strcpy(pedido->complemento, complemento);
    strcpy(pedido->cpf, cpf);
    pedido->num_casa= num_casa;
    pedido->prox= NULL;

    if(inicio_fila == NULL){

        inicio_fila = pedido;
        fim_fila = pedido;

    }else{

        fim_fila->prox = pedido;
        fim_fila = pedido;
    }
}

dados_pedido *entrega_pedido() {
    if (inicio_fila == NULL) {
        return NULL;
    }

    dados_pedido *pedido = inicio_fila;
    inicio_fila = inicio_fila->prox;

    if (inicio_fila == NULL) {
        fim_fila = NULL; // fila ficou vazia após remoção
    }

    return pedido;
}



void add_pilha(pilha *p,int codigo_produto){
    
    int limite = limite_pilha(p->tipo);
    
    if(p->topo == NULL){

        caixa *c = construtor_caixa(codigo_produto);
        p->topo = c;
        p->tam ++;

    }else if(p->topo->qtd_produtos < limite){
                
        produtos_na_caixa *novo = malloc(sizeof(produtos_na_caixa));
        novo->codigo_produto = codigo_produto;
        novo->prox = p->topo->inicio;
        p->topo->inicio = novo;
        p->topo->qtd_produtos ++;

    }else{
        
        caixa *c = construtor_caixa(codigo_produto);
        c->prox = p->topo;
        p->topo = c;
        p->tam ++;
    } 

}

void imprimir_pilhas(pilha *p, char *nome){

    caixa *aux = p->topo;
    int num_produto = 1;

    printf("\n\n\n\n------ PILHA DE %s-------\n\n", nome);
    
    while(aux != NULL){
        produtos_na_caixa *produto = aux->inicio;
        printf("------ CAIXA %d ------\n", aux->codigo_caixa);
        while(produto != NULL){
            printf("***** PRODUTO %d *****\n",num_produto );
            printf("CODIGO DO PRODUTO: %d\n\n",produto->codigo_produto);
            
            produto = produto->prox;
            num_produto ++;
        }

        aux = aux->prox;
        num_produto = 1;
    }

}
int buscar_produto_pilhas(pilha *p, int codigo){

    caixa *aux = p->topo;
    
    while(aux != NULL){
        produtos_na_caixa *produto = aux->inicio;
        while(produto != NULL){
            
            if(produto->codigo_produto == codigo){

                return 1;

            }
            produto = produto->prox;
        }

        aux = aux->prox;
    }
    return 0;
}

caixa *remover_caixa_pilha(pilha *p){ 
    caixa * lixo = NULL;
    if(p->topo != NULL){
        lixo = p->topo;
        p->topo =p->topo->prox;
    }
    return lixo;

}

void add_caixa_pilha(pilha *p, caixa * c){ 
    
    if(p->topo == NULL){
        p->topo = c;
    }else{
        c->prox = p->topo;
        p->topo = c;
    }
}


NO *remover_produto_lista(int codigo){
    NO *aux = inicio;
    NO *produto_vendido_inicio = inicio;
    NO *produto_vendido_fim = fim;
    NO *produto_vendido_meio;
    if(inicio == NULL){

        printf("\n----- Lista Vazia!-----\n");
        return NULL;
    }else if(produto_vendido_inicio->codigo == codigo){

        inicio = produto_vendido_inicio->prox;

        return produto_vendido_inicio;
    }else if(produto_vendido_fim->codigo == codigo){
            
            while (aux->prox!= fim){
                aux = aux->prox;
            }
            fim = aux;        

        return produto_vendido_fim;
    }else{

        while (aux->prox->codigo != codigo){
            aux = aux->prox;            
        }
       

        produto_vendido_meio = aux->prox;
        aux->prox = produto_vendido_meio->prox;
        
        return produto_vendido_meio;

    }
}

produtos_na_caixa *remover_produto_pilha(int codigo, pilha *p, pilha *pil_aux){

    produtos_na_caixa *produto_vendido;
    caixa *caixa_retirada;
    caixa *caixa_equilibrio = p->topo;

    if(p->topo == NULL){

        printf("----- PILHA VAZIA -----");
        return NULL;
    }
    
    while(p->topo != NULL){
        produtos_na_caixa * aux_caminhada =  p->topo->inicio;
            // produto no começo da caixa
        if (p->topo->inicio != NULL && p->topo->inicio->codigo_produto == codigo){

            produto_vendido = p->topo->inicio;
            caixa_retirada = p->topo;
            p->topo = p->topo->prox;

            caixa_retirada->inicio = caixa_retirada->inicio->prox;
            caixa_retirada->qtd_produtos--;
            

            organizar_pilha_posvenda(p,pil_aux, caixa_retirada, caixa_equilibrio);
            return produto_vendido;

        }else if (p->topo->fim != NULL && p->topo->fim->codigo_produto == codigo){
            aux_caminhada = p->topo->inicio;
            while (aux_caminhada->prox != NULL && aux_caminhada->prox->codigo_produto == codigo){
                
                aux_caminhada = aux_caminhada->prox;
            }
            
            produto_vendido = p->topo->fim;
            caixa_retirada = p->topo;
            p->topo = p->topo->prox;
            
            caixa_retirada->fim = aux_caminhada;
            caixa_retirada->qtd_produtos--;

            organizar_pilha_posvenda(p,pil_aux, caixa_retirada, caixa_equilibrio);
            return produto_vendido;
            
        }else{
            aux_caminhada =  p->topo->inicio;
            while(aux_caminhada != NULL && aux_caminhada->prox != NULL){    
                if(aux_caminhada->prox->codigo_produto == codigo){
                
                    produto_vendido = aux_caminhada->prox;
                    caixa_retirada = p->topo;   
                    p->topo = p->topo->prox;
                
                    //remocao do meio
                    aux_caminhada->prox = produto_vendido->prox;
                    caixa_retirada->qtd_produtos--;


                    // caixa *c_aux = remover_caixa_pilha(p);
                    // //joga o que ta na pilha aux para a pilha original exceto a caixa que esta na base 
                    // //a caixa que esta na base vc vai usar para equilibrar a c_aux, depois adiciona a c_aux e depois a base
                    organizar_pilha_posvenda(p,pil_aux, caixa_retirada, caixa_equilibrio);
                    return produto_vendido;                                        
                }
                aux_caminhada = aux_caminhada->prox;
            }
        }
        add_caixa_pilha(pil_aux, remover_caixa_pilha(p));
        
        //eu preciso desempilha a caixa do topo e jogar na auxiliar
       
    }
    
    printf("\n-------Produto nao encontrado ------\n");
    return NULL;
}

void organizar_pilha_posvenda(pilha *p, pilha *pil_aux, caixa *caixa_retirada,caixa *caixa_equilibrio){
    
    if(caixa_equilibrio != caixa_retirada){

        while(pil_aux->topo != caixa_equilibrio){
            add_caixa_pilha(p, remover_caixa_pilha(pil_aux));
            
        }
        
        
        // caixa so tem um ultimo item
       if(caixa_equilibrio->inicio != NULL && caixa_equilibrio->inicio->prox == NULL){
            // pegamos o ultimo item que sobrou da caixa_equilibrio e colocamos na caixa_retirada
            caixa_equilibrio->inicio->prox = caixa_retirada->inicio;
            caixa_retirada->inicio = caixa_equilibrio->inicio;           
            
            // jogamos fora a caixa_equilibrio
            free(caixa_equilibrio);

            //colocamos a caixa_retirada novamente no topo da pilha original
            add_caixa_pilha(p,caixa_retirada);

        }

        // pegamos o ultimo item da caixa_equilibrio e colocamos no fim da caixa_retirada
        caixa_retirada->fim->prox = caixa_equilibrio->fim;
        caixa_retirada->fim = caixa_equilibrio->fim;
        
        //tentamos achar o item antes do fim da caixa_equilibrio
        produtos_na_caixa *aux = caixa_equilibrio->inicio;
        if (aux != NULL) {
            while(aux->prox != NULL && aux->prox != caixa_equilibrio->fim){
                aux = aux->prox;
            }
        caixa_equilibrio->fim = aux;
}

        //coloca novamente a caixa_retirada no topo da pilha original
        add_caixa_pilha(p,caixa_retirada);
        
        // coloca agora a caixa_equilibrio no topo da pilha original
        add_caixa_pilha(p,caixa_equilibrio);
        
        
    }else{
        //caso quando a caixa_retirada e caixa_equilibrio sao iguais e a caixa so tem um item

        if(caixa_equilibrio->inicio == NULL){
            free(caixa_equilibrio);
        }
        // basicamente a gente coloca a caixa de volta na pilha depois que a gente rertira o item dela, caso ela um ou mais produtos
        caixa_equilibrio->prox = p->topo;
        p->topo = caixa_equilibrio;
    }
}



void visualizar_produto_vendido(NO *produtovendido){

// produtos_na_caixa *vendido = remover_pilha(cod_produto_comprado, p, auxiliar);
    if (produtovendido != NULL) {

        printf("\n------DADOS DO PRODUTO VENDIDO------\n\n");
        printf("CODIGO DO PRODUTO: %d\n", produtovendido->codigo);
        printf("TIPO DO PRODUTO: %s\n", tipo_para_string(produtovendido->tipo));
        printf("DESCRICAO DO PRODUTO: %s\n", produtovendido->desc);
        printf("PRECO DO PRODUTO: %.2f\n\n", produtovendido->preco); 
        
        printf("\n---PARABENS PELA COMPRA!!!---\n");
    } else {
         printf("\n---PRODUTO NÃO ENCONTRADO!!!---\n");
    }
    
}


void visualizar_produtos_tipo(tipoproduto tipo){

    NO *aux = inicio;

    printf("-------- PRODUTOS NA LISTA ---------\n");
    while (aux != NULL){

        if(aux->tipo == tipo){
            printf("CODIGO DO PRODUTO: %d\n", aux->codigo);
            printf("TIPO DO PRODUTO: %s\n", tipo_para_string(aux->tipo));
            printf("DESCRICAO DO PRODUTO: %s\n", aux->desc);
            printf("PRECO DO PRODUTO: %.2f\n\n", aux->preco);  
        }       
        aux = aux->prox;
    }    

}
void visualizar_produto_entregador(dados_pedido *produto_entrega){

    if(produto_entrega == NULL){
        printf("\n\n******* NENHUM PRODUTO PARA SER ENTREGUE *******\n\n\n\n\n");
        
    }else{
        printf("\n\n--------- DADOS DO PRODUTO A SER ENTREGUE ---------\n\n");
    
        printf("CODIGO DO PRODUTO: %d\n", produto_entrega->codigo);
        printf("TIPO DO PRODUTO: %s\n", tipo_para_string(produto_entrega->tipo));
        printf("DESCRICAO DO PRODUTO: %s\n", produto_entrega->desc);
        printf("PRECO DO PRODUTO: %.2f\n\n", produto_entrega->preco);  
        
        printf("--------- DADOS DO DESTINATARIO ---------\n\n");
    
        printf("NOME DO CLIENTE: %s", produto_entrega->nome_do_cliente);
        printf("CPF DO CLIENTE: %s", produto_entrega->cpf);
        printf("NOME DA RUA: %s", produto_entrega->nome_da_rua);
        printf("CEP: %s", produto_entrega->cep);
        printf("NUMERO DA CASA: %d\n", produto_entrega->num_casa);  
        printf("COMPLEMENTO: %s", produto_entrega->complemento);  
        
        printf("\n\n------ PRODUTO SAINDO PRA ENTREGA... ------\n\n");
    }
}

void visualizar_produtos_preco(float preco_limite_min, float preco_limite_max){

    NO *aux = inicio;

    printf("-------- PRODUTOS NA LISTA ---------\n\n");
    while (aux != NULL){

        if(aux->preco >= preco_limite_min && aux->preco <= preco_limite_max){
            printf("CODIGO DO PRODUTO: %d\n", aux->codigo);
            printf("TIPO DO PRODUTO: %s\n", tipo_para_string(aux->tipo));
            printf("DESCRICAO DO PRODUTO: %s\n", aux->desc);
            printf("PRECO DO PRODUTO: %.2f\n\n", aux->preco);  
        }       
        aux = aux->prox;
    }    

}

void cadastro_cliente(NO * produto_removido_lista){
    char nome_do_cliente[50],nome_da_rua[50],complemento[100],cpf[20],cep[20];
    int num_casa;
      
    printf("\n---- FACA SEU CADASTRO PARA CONCLUSAO DA COMPRA ----\n\n");
    

    printf("Seu nome: ");
    fgets(nome_do_cliente,50,stdin);
    

    printf("Seu CPF(somente numeros):");
    fgets(cpf,20,stdin);
        
    printf("CEP: ");
    fgets(cep,20,stdin);

    printf("Nome da rua: ");
    fgets(nome_da_rua,50,stdin);
    
    printf("Numero da casa:");
    scanf("%d", &num_casa);
    limpar_buffer();

    printf("Complemento: ");
    fgets(complemento,100,stdin);
    

    criar_pedido(produto_removido_lista,nome_do_cliente,cpf,nome_da_rua,num_casa,complemento,cep);

}

void verif_senha_adm(){
    int cod_adm;

    while(1){
        printf("\nDigite a senha de administrador: ");
        scanf("%d", &cod_adm);

        if(cod_adm == SENHA_ADMIN){
            break;
        }else{
    
            printf("Senha incorreta. Tente novamente!\n");
        }
    }
}

pilha *transformando_tipo_em_pilha(tipoproduto tipo_escolhido,pilha *Leash,pilha *Parafina, pilha *Quilhas, pilha *Decks_antiderrapantes){
    pilha *p ;
    if (tipo_escolhido == LEASH) {
    return Leash;
    } else if (tipo_escolhido == PARAFINA) {
    return Parafina;
    } else if (tipo_escolhido == QUILHAS) {
    return Quilhas;
    } else {
    return Decks_antiderrapantes;
    }
    
    return p;
}

void usuario_cliente(pilha *Leash, pilha *Parafina, pilha *Quilhas, pilha *Decks_antiderrapantes, pilha *auxiliar) {
    int escolha_visualizar, op, cod_produto_comprado;
    float preco_max, preco_min;
    pilha *p;
    tipoproduto tipo_escolhido_compra;

    do {
        op = menu_cliente();

        switch (op) {
            case 1:
                while (1) {
                    printf("\n----- Visualizar por tipo ou por preco? -----\n\n");
                    printf("1 - tipo\n");
                    printf("2 - preco\n");
                    printf("Digite sua escolha: ");
                    scanf("%d", &escolha_visualizar);
                    limpar_buffer();

                    if (escolha_visualizar == 1) {
                        printf("\n---Escolha o tipo do produto:---\n");
                        visualizar_produtos_tipo(escolha_de_tipos());
                        break;
                    } else if (escolha_visualizar == 2) {
                        printf("\n--- Escolha o limite de preço do produto ---\n");
                        printf("Preço máximo: ");
                        scanf("%f", &preco_max);
                        limpar_buffer();
                        printf("Preço mínimo: ");
                        scanf("%f", &preco_min);
                        limpar_buffer();

                        visualizar_produtos_preco(preco_min, preco_max);
                        break;
                    } else {
                        printf("\nEscolha inválida. Tente novamente!\n");
                    }
                }
                break;

            case 2:
                printf("\n---Escolha o tipo do produto para compra---\n");
                tipo_escolhido_compra = escolha_de_tipos();

                p = transformando_tipo_em_pilha(tipo_escolhido_compra, Leash, Parafina, Quilhas, Decks_antiderrapantes);

                int condicao = 0;

                do {
                    printf("\n--- Informe agora o codigo do produto ---\n");
                    printf("Codigo: ");
                    scanf("%d", &cod_produto_comprado);
                    limpar_buffer();

                    condicao = buscar_produto_pilhas(p, cod_produto_comprado);

                    if (!condicao) {
                        printf("------ CÓDIGO DO PRODUTO NÃO ENCONTRADO ------\n");
                    }
                } while (!condicao);

                produtos_na_caixa *vendido = remover_produto_pilha(cod_produto_comprado, p, auxiliar);
                NO *produto_removido_lista = remover_produto_lista(vendido->codigo_produto);

                cadastro_cliente(produto_removido_lista);
                visualizar_produto_vendido(produto_removido_lista);
                break;

            default:
                if (op == 0) {
                    printf("\n------ SISTEMA ENCERRADO ------\n");
                } else {
                    printf("\n------- Opção inválida! --------\n");
                }
        }
    } while (op != 0);
}
void usuario_administrador(pilha *Leash, pilha *Parafina, pilha *Quilhas, pilha *Decks_antiderrapantes, pilha *auxiliar) {
    tipoproduto tipo_escolhido;
    pilha *p;

    printf("\n------ ENTRANDO COMO ADMINISTRADOR -----\n\n");
    
    verif_senha_adm();
    
    printf("\n------ Acesso Liberado! ------\n");
            
    int codigo_existente;
    char desc_prod[100];
    float preco_prod;
    int opcao, cod_produto_pilha, cod_produto_lista;
            
            
    do {
        opcao = menu_adm();
        switch (opcao) {
            case 1:
                imprimir_produtos();
                break;
                        
            case 2:
                tipo_escolhido = escolha_de_tipos();
                        

                p = transformando_tipo_em_pilha(tipo_escolhido,Leash,Parafina,Quilhas,Decks_antiderrapantes);
                        
    
                imprimir_pilhas(p,tipo_para_string(tipo_escolhido));
                break;
                        
            case 3:
                tipo_escolhido = escolha_de_tipos();
                        
                p = transformando_tipo_em_pilha(tipo_escolhido,Leash,Parafina,Quilhas,Decks_antiderrapantes);
                        
                    
                printf("\nCodigo do produto que quer adicionar: ");
                scanf("%d", &cod_produto_pilha);
    
                add_pilha(p,cod_produto_pilha);
    
                printf("\n------ PRODUTO ADICIONADO COM SUCESSO ------\n");
                break;
                        
            case 4:
                    
                do {
                    printf("\nCodigo do produto que quer adicionar: ");
                    scanf("%d", &cod_produto_lista);
                    limpar_buffer();
    
                    codigo_existente = buscar_produtos_lista(cod_produto_lista);
                            
                    if(codigo_existente == 1) {
                        printf("\n-----Produto com este código ja existente. Tente outro codigo.-----\n");
                    }
                } while (codigo_existente == 1);
    
                    tipo_escolhido = escolha_de_tipos();
                        
                    printf("\nEscreva a descrição do produto: ");
                    scanf("%99s", desc_prod);
                    limpar_buffer();
    
                    printf("\nDigite o preco do produto: ");
                    scanf("%f", &preco_prod);
                    limpar_buffer();
    
                    add(cod_produto_lista,tipo_escolhido,desc_prod,preco_prod);
    
                    printf("\n------ PRODUTO ADICIONADO COM SUCESSO ------\n");
    
                    break;
                    
            default:
                if(opcao == 0){
    
                printf("\n------ SAINDO DO MENU ------\n");
    
                }else{
                    printf("\n-------Opcao invalida!--------\n");
                }
        }
    } while (opcao != 0);
            
}


void limpar_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(){

    pilha *Leash = construtor_pilha(LEASH);
    pilha *Parafina = construtor_pilha(PARAFINA);
    pilha *Quilhas = construtor_pilha(QUILHAS);
    pilha *Decks_antiderrapantes = construtor_pilha(DECKS);
    pilha *auxiliar = construtor_pilha(AUXILIAR);
    
    
    // LEASH
    add(2001, LEASH, "Leash resistente para ondas grandes", 21.99); add_pilha(Leash, 2001);
    add(2002, LEASH, "Leash leve para iniciantes", 22.99); add_pilha(Leash, 2002);
    add(2003, LEASH, "Leash profissional de alta tração", 23.99); add_pilha(Leash, 2003);
    add(2004, LEASH, "Leash reforçado com dupla costura", 24.99); add_pilha(Leash, 2004);
    add(2005, LEASH, "Leash confortável com tornozeleira macia", 25.99); add_pilha(Leash, 2005);
    add(2006, LEASH, "Leash durável para longboards", 26.99); add_pilha(Leash, 2006);
    add(2007, LEASH, "Leash ultraleve para manobras rápidas", 27.99); add_pilha(Leash, 2007);
    add(2008, LEASH, "Leash com engate rápido", 28.99); add_pilha(Leash, 2008);
    add(2009, LEASH, "Leash com rotação 360º", 29.99); add_pilha(Leash, 2009);
    add(2010, LEASH, "Leash ecológico de material reciclado", 30.99); add_pilha(Leash, 2010);
    add(2011, LEASH, "Leash com sistema antifricção", 31.99); add_pilha(Leash, 2011);
    add(2012, LEASH, "Leash para águas frias", 32.99); add_pilha(Leash, 2012);
    add(2013, LEASH, "Leash flexível com proteção UV", 33.99); add_pilha(Leash, 2013);
    add(2014, LEASH, "Leash com ponta reforçada", 34.99); add_pilha(Leash, 2014);
    add(2015, LEASH, "Leash para competição", 35.99); add_pilha(Leash, 2015);
    add(2016, LEASH, "Leash com design ergonômico", 36.99); add_pilha(Leash, 2016);
    add(2017, LEASH, "Leash testado em grandes ondas", 37.99); add_pilha(Leash, 2017);
    add(2018, LEASH, "Leash importado com ajuste rápido", 38.99); add_pilha(Leash, 2018);
    add(2019, LEASH, "Leash com camada dupla", 39.99); add_pilha(Leash, 2019);
    add(2020, LEASH, "Leash ideal para pranchas pequenas", 40.99); add_pilha(Leash, 2020);
    add(2021, LEASH, "Leash colorido de alta visibilidade", 41.99); add_pilha(Leash, 2021);
    add(2022, LEASH, "Leash ajustável para todos os tamanhos", 42.99); add_pilha(Leash, 2022);
    add(2023, LEASH, "Leash leve e resistente", 43.99); add_pilha(Leash, 2023);
    add(2024, LEASH, "Leash com tecnologia antiderrapante", 44.99); add_pilha(Leash, 2024);
    add(2025, LEASH, "Leash com trava de segurança", 45.99); add_pilha(Leash, 2025);

    
    add(3001, PARAFINA, "Parafina tropical para dias quentes", 15.99); add_pilha(Parafina, 3001);
    add(3002, PARAFINA, "Parafina fria para águas geladas", 16.49); add_pilha(Parafina, 3002);
    add(3003, PARAFINA, "Parafina universal para todas as condições", 17.49); add_pilha(Parafina, 3003);
    add(3004, PARAFINA, "Parafina com aroma cítrico", 18.99); add_pilha(Parafina, 3004);
    add(3005, PARAFINA, "Parafina com textura macia", 19.99); add_pilha(Parafina, 3005);
    add(3006, PARAFINA, "Parafina com maior aderência", 20.99); add_pilha(Parafina, 3006);
    add(3007, PARAFINA, "Parafina para performance", 21.99); add_pilha(Parafina, 3007);
    add(3008, PARAFINA, "Parafina de secagem rápida", 22.99); add_pilha(Parafina, 3008);
    add(3009, PARAFINA, "Parafina biodegradável", 23.49); add_pilha(Parafina, 3009);
    add(3010, PARAFINA, "Parafina artesanal", 24.49); add_pilha(Parafina, 3010);
    add(3011, PARAFINA, "Parafina com cor vibrante", 25.99); add_pilha(Parafina, 3011);
    add(3012, PARAFINA, "Parafina resistente à água salgada", 26.49); add_pilha(Parafina, 3012);
    add(3013, PARAFINA, "Parafina para treino intensivo", 27.99); add_pilha(Parafina, 3013);
    add(3014, PARAFINA, "Parafina para água doce", 28.99); add_pilha(Parafina, 3014);
    add(3015, PARAFINA, "Parafina econômica", 29.49); add_pilha(Parafina, 3015);
    add(3016, PARAFINA, "Parafina com textura firme", 30.49); add_pilha(Parafina, 3016);
    add(3017, PARAFINA, "Parafina multitemperatura", 31.99); add_pilha(Parafina, 3017);
    add(3018, PARAFINA, "Parafina com cera de abelha", 32.49); add_pilha(Parafina, 3018);
    add(3019, PARAFINA, "Parafina especial para pranchas novas", 33.99); add_pilha(Parafina, 3019);
    add(3020, PARAFINA, "Parafina de longa duração", 34.99); add_pilha(Parafina, 3020);
    add(3021, PARAFINA, "Parafina para pranchas soft", 35.49); add_pilha(Parafina, 3021);
    add(3022, PARAFINA, "Parafina com fórmula australiana", 36.49); add_pilha(Parafina, 3022);
    add(3023, PARAFINA, "Parafina profissional", 37.99); add_pilha(Parafina, 3023);
    add(3024, PARAFINA, "Parafina com embalagem reciclável", 38.99); add_pilha(Parafina, 3024);
    add(3025, PARAFINA, "Parafina com extra aderência", 39.99); add_pilha(Parafina, 3025);


    add(4001, QUILHAS, "Quilha central removível", 49.99); add_pilha(Quilhas, 4001);
    add(4002, QUILHAS, "Quilhas para manobras radicais", 50.99); add_pilha(Quilhas, 4002);
    add(4003, QUILHAS, "Quilhas com fibra de carbono", 51.99); add_pilha(Quilhas, 4003);
    add(4004, QUILHAS, "Quilhas com base larga", 52.99); add_pilha(Quilhas, 4004);
    add(4005, QUILHAS, "Quilhas reforçadas para ondas grandes", 53.99); add_pilha(Quilhas, 4005);
    add(4006, QUILHAS, "Quilhas de encaixe rápido", 54.99); add_pilha(Quilhas, 4006);
    add(4007, QUILHAS, "Quilhas para pranchas fish", 55.99); add_pilha(Quilhas, 4007);
    add(4008, QUILHAS, "Quilhas com material flexível", 56.99); add_pilha(Quilhas, 4008);
    add(4009, QUILHAS, "Quilhas resistentes a impacto", 57.99); add_pilha(Quilhas, 4009);
    add(4010, QUILHAS, "Quilhas com tecnologia antiflexão", 58.99); add_pilha(Quilhas, 4010);
    add(4011, QUILHAS, "Quilhas para ondas pequenas", 59.99); add_pilha(Quilhas, 4011);
    add(4012, QUILHAS, "Quilhas para velocidade extra", 60.99); add_pilha(Quilhas, 4012);
    add(4013, QUILHAS, "Quilhas com desenho hidrodinâmico", 61.99); add_pilha(Quilhas, 4013);
    add(4014, QUILHAS, "Quilhas de competição", 62.99); add_pilha(Quilhas, 4014);
    add(4015, QUILHAS, "Quilhas para pranchas retrô", 63.99); add_pilha(Quilhas, 4015);
    add(4016, QUILHAS, "Quilhas de plástico reforçado", 64.99); add_pilha(Quilhas, 4016);
    add(4017, QUILHAS, "Quilhas 3D impressas", 65.99); add_pilha(Quilhas, 4017);
    add(4018, QUILHAS, "Quilhas com alto desempenho", 66.99); add_pilha(Quilhas, 4018);
    add(4019, QUILHAS, "Quilhas para iniciantes", 67.99); add_pilha(Quilhas, 4019);
    add(4020, QUILHAS, "Quilhas para tubos profundos", 68.99); add_pilha(Quilhas, 4020);
    add(4021, QUILHAS, "Quilhas com borda afiada", 69.99); add_pilha(Quilhas, 4021);
    add(4022, QUILHAS, "Quilhas com sistema universal", 70.99); add_pilha(Quilhas, 4022);
    add(4023, QUILHAS, "Quilhas estilo twin fin", 71.99); add_pilha(Quilhas, 4023);
    add(4024, QUILHAS, "Quilhas ajustáveis", 72.99); add_pilha(Quilhas, 4024);
    add(4025, QUILHAS, "Quilhas com design transparente", 73.99); add_pilha(Quilhas, 4025);

    add(5001, DECKS, "Deck antiderrapante para manobras", 34.99); add_pilha(Decks_antiderrapantes, 5001);
    add(5002, DECKS, "Deck confortável com espuma premium", 35.99); add_pilha(Decks_antiderrapantes, 5002);
    add(5003, DECKS, "Deck com adesivo forte", 36.99); add_pilha(Decks_antiderrapantes, 5003);
    add(5004, DECKS, "Deck dividido em 3 partes", 37.99); add_pilha(Decks_antiderrapantes, 5004);
    add(5005, DECKS, "Deck com alta tração", 38.99); add_pilha(Decks_antiderrapantes, 5005);
    add(5006, DECKS, "Deck com relevo ergonômico", 39.99); add_pilha(Decks_antiderrapantes, 5006);
    add(5007, DECKS, "Deck com canto elevado", 40.99); add_pilha(Decks_antiderrapantes, 5007);
    add(5008, DECKS, "Deck para longboards", 41.99); add_pilha(Decks_antiderrapantes, 5008);
    add(5009, DECKS, "Deck antiderrapante texturizado", 42.99); add_pilha(Decks_antiderrapantes, 5009);
    add(5010, DECKS, "Deck de fácil aplicação", 43.99); add_pilha(Decks_antiderrapantes, 5010);
    add(5011, DECKS, "Deck com aba lateral", 44.99); add_pilha(Decks_antiderrapantes, 5011);
    add(5012, DECKS, "Deck com acabamento premium", 45.99); add_pilha(Decks_antiderrapantes, 5012);
    add(5013, DECKS, "Deck resistente à água salgada", 46.99); add_pilha(Decks_antiderrapantes, 5013);
    add(5014, DECKS, "Deck colorido para maior visibilidade", 47.99); add_pilha(Decks_antiderrapantes, 5014);
    add(5015, DECKS, "Deck emborrachado antideslizante", 48.99); add_pilha(Decks_antiderrapantes, 5015);
    add(5016, DECKS, "Deck leve para performance", 49.99); add_pilha(Decks_antiderrapantes, 5016);
    add(5017, DECKS, "Deck com tecnologia de amortecimento", 50.99); add_pilha(Decks_antiderrapantes, 5017);
    add(5018, DECKS, "Deck resistente ao sol", 51.99); add_pilha(Decks_antiderrapantes, 5018);
    add(5019, DECKS, "Deck com padrão geométrico", 52.99); add_pilha(Decks_antiderrapantes, 5019);
    add(5020, DECKS, "Deck com design moderno", 53.99); add_pilha(Decks_antiderrapantes, 5020);
    add(5021, DECKS, "Deck para pés firmes", 54.99); add_pilha(Decks_antiderrapantes, 5021);
    add(5022, DECKS, "Deck de rápida instalação", 55.99); add_pilha(Decks_antiderrapantes, 5022);
    add(5023, DECKS, "Deck reciclável", 56.99); add_pilha(Decks_antiderrapantes, 5023);
    add(5024, DECKS, "Deck especial para surfistas avançados", 57.99); add_pilha(Decks_antiderrapantes, 5024);
    add(5025, DECKS, "Deck com resistência prolongada", 58.99); add_pilha(Decks_antiderrapantes, 5025);
    
 
    int inicializador_sistema = 1;
    while (inicializador_sistema == 1){
            
        switch (menu_inicial())
        {
        case 0:
            printf("\n\n----- Sistema Finalizado! -----\n\n");
            inicializador_sistema = 0;
            break;
        case 1:            
            usuario_cliente(Leash,Parafina, Quilhas, Decks_antiderrapantes,auxiliar);       
            break;
        case 2:            
            usuario_administrador(Leash,Parafina, Quilhas, Decks_antiderrapantes,auxiliar);
            break;
        case 3:
            visualizar_produto_entregador(entrega_pedido());
            break;
        default:
            printf("\n------ Usuario nao encontrado. Tente novamente ------\n\n");
            break;
        }
    }


    return 0; 
} 




