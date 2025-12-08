#include <stdio.h>
#include <string.h>

// =====================================================================
// ESTRUTURAS
// =====================================================================

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct {
    int codigo;
    char nome[50];
    char endereco[80];
    char telefone[20];
} Cliente;

typedef struct {
    int codigo;
    char nome[50];
    char telefone[20];
    char cargo[30];
    float salario;
} Funcionario;

typedef struct {
    int numero;
    int capacidade;
    float valor;
    char status; // 'D' = desocupado, 'O' = ocupado
} Quarto;

typedef struct {
    int codigo;
    Data entrada;
    Data saida;
    int diarias;
    int codCliente;
    int numQuarto;
    char ativa; // 'S' = ativa, 'N' = finalizada
} Estadia;

// =====================================================================
// FUNÇÕES AUXILIARES
// =====================================================================

int dataParaDias(Data d){
    return d.ano * 365 + d.mes * 30 + d.dia;
}

int calculaDiarias(Data e, Data s){
    int dif = dataParaDias(s) - dataParaDias(e);
    if(dif <= 0) return 1;
    return dif;
}

// =====================================================================
// CLIENTES
// =====================================================================

int gerarCodigoCliente(){
    FILE *f = fopen("clientes.dat", "rb");
    if(!f) return 1;
    Cliente c;
    int ultimo = 0;
    while(fread(&c, sizeof(Cliente), 1, f)){
        ultimo = c.codigo;
    }
    fclose(f);
    return ultimo + 1;
}

void cadastrarCliente(){
    Cliente c;
    c.codigo = gerarCodigoCliente();

    printf("Codigo: %d\n", c.codigo);
    getchar();
    printf("Nome: ");
    fgets(c.nome, 50, stdin);
    printf("Endereco: ");
    fgets(c.endereco, 80, stdin);
    printf("Telefone: ");
    fgets(c.telefone, 20, stdin);

    FILE *f = fopen("clientes.dat", "ab");
    fwrite(&c, sizeof(Cliente), 1, f);
    fclose(f);

    printf("Cliente cadastrado!\n");
}

int buscarCliente(int codigo, Cliente *c){
    FILE *f = fopen("clientes.dat", "rb");
    if(!f) return 0;

    while(fread(c, sizeof(Cliente), 1, f)){
        if(c->codigo == codigo){
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void pesquisarCliente(){
    FILE *f = fopen("clientes.dat", "rb");
    if(!f){
        printf("Nao ha clientes cadastrados.\n");
        return;
    }

    int opcao, cod;
    Cliente c;
    char nome[50];

    printf("Pesquisar por: 1-Codigo 2-Nome: ");
    scanf("%d", &opcao);
    getchar();

    if(opcao == 1){
        printf("Codigo: ");
        scanf("%d", &cod);

        while(fread(&c, sizeof(Cliente), 1, f)){
            if(c.codigo == cod){
                printf("\nCodigo: %d\nNome: %sEndereco: %sTelefone: %s\n",
                    c.codigo, c.nome, c.endereco, c.telefone);
                fclose(f);
                return;
            }
        }
        printf("Nao encontrado.\n");

    } else {
        printf("Digite parte do nome: ");
        fgets(nome, 50, stdin);

        int achou = 0;
        while(fread(&c, sizeof(Cliente), 1, f)){
            if(strstr(c.nome, nome)){
                printf("\nCodigo: %d\nNome: %sEndereco: %sTelefone: %s\n",
                    c.codigo, c.nome, c.endereco, c.telefone);
                achou = 1;
            }
        }
        if(!achou) printf("Nao encontrado.\n");
    }

    fclose(f);
}

// =====================================================================
// FUNCIONARIOS
// =====================================================================

int gerarCodigoFuncionario(){
    FILE *f = fopen("funcionarios.dat", "rb");
    if(!f) return 1;
    Funcionario x;
    int ultimo = 0;

    while(fread(&x, sizeof(Funcionario), 1, f)){
        ultimo = x.codigo;
    }

    fclose(f);
    return ultimo + 1;
}

void cadastrarFuncionario(){
    Funcionario f;
    f.codigo = gerarCodigoFuncionario();

    printf("Codigo: %d\n", f.codigo);
    getchar();
    printf("Nome: ");
    fgets(f.nome, 50, stdin);
    printf("Telefone: ");
    fgets(f.telefone, 20, stdin);
    printf("Cargo: ");
    fgets(f.cargo, 30, stdin);
    printf("Salario: ");
    scanf("%f", &f.salario);

    FILE *arq = fopen("funcionarios.dat", "ab");
    fwrite(&f, sizeof(Funcionario), 1, arq);
    fclose(arq);

    printf("Funcionario cadastrado!\n");
}

void pesquisarFuncionario(){
    FILE *f = fopen("funcionarios.dat", "rb");
    if(!f){
        printf("Nao ha funcionarios.\n");
        return;
    }

    int opcao, cod;
    char nome[50];
    Funcionario x;

    printf("Pesquisar por: 1-Codigo 2-Nome: ");
    scanf("%d", &opcao);
    getchar();

    if(opcao == 1){
        printf("Codigo: ");
        scanf("%d", &cod);

        while(fread(&x, sizeof(Funcionario), 1, f)){
            if(x.codigo == cod){
                printf("Nome: %sTelefone: %sCargo: %sSalario: %.2f\n",
                    x.nome, x.telefone, x.cargo, x.salario);
                fclose(f);
                return;
            }
        }
        printf("Nao encontrado.\n");

    } else {
        printf("Nome: ");
        fgets(nome, 50, stdin);

        int achou = 0;
        while(fread(&x, sizeof(Funcionario), 1, f)){
            if(strstr(x.nome, nome)){
                printf("Codigo: %d\nNome: %sTelefone: %sCargo: %sSalario: %.2f\n",
                    x.codigo, x.nome, x.telefone, x.cargo, x.salario);
                achou = 1;
            }
        }

        if(!achou) printf("Nao encontrado.\n");
    }

    fclose(f);
}

// =====================================================================
// QUARTOS
// =====================================================================

void cadastrarQuarto(){
    Quarto q;

    printf("Numero do quarto: ");
    scanf("%d", &q.numero);

    printf("Capacidade: ");
    scanf("%d", &q.capacidade);

    printf("Valor diaria: ");
    scanf("%f", &q.valor);

    q.status = 'D';

    FILE *f = fopen("quartos.dat", "ab");
    fwrite(&q, sizeof(Quarto), 1, f);
    fclose(f);

    printf("Quarto cadastrado!\n");
}

int buscarQuarto(int numero, Quarto *q){
    FILE *f = fopen("quartos.dat", "rb");
    if(!f) return 0;

    while(fread(q, sizeof(Quarto), 1, f)){
        if(q->numero == numero){
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

void atualizarStatus(int numero, char st){
    FILE *f = fopen("quartos.dat", "r+b");
    Quarto q;

    while(fread(&q, sizeof(Quarto), 1, f)){
        if(q.numero == numero){
            q.status = st;
            fseek(f, -sizeof(Quarto), SEEK_CUR);
            fwrite(&q, sizeof(Quarto), 1, f);
            break;
        }
    }
    fclose(f);
}

// =====================================================================
// ESTADIAS
// =====================================================================

int gerarCodigoEstadia(){
    FILE *f = fopen("estadias.dat", "rb");
    if(!f) return 1;

    Estadia e;
    int ultimo = 0;

    while(fread(&e, sizeof(Estadia), 1, f)){
        ultimo = e.codigo;
    }

    fclose(f);
    return ultimo + 1;
}

int quartoDisponivel(int numero, Data entrada, Data saida){
    FILE *f = fopen("estadias.dat", "rb");
    if(!f) return 1;

    Estadia e;
    int eIni = dataParaDias(entrada);
    int eFim = dataParaDias(saida);

    while(fread(&e, sizeof(Estadia), 1, f)){
        if(e.numQuarto == numero && e.ativa == 'S'){
            int sIni = dataParaDias(e.entrada);
            int sFim = dataParaDias(e.saida);

            if(!(eFim <= sIni || eIni >= sFim)){
                fclose(f);
                return 0;
            }
        }
    }

    fclose(f);
    return 1;
}

int encontrarQuarto(int qtd, Data entrada, Data saida){
    FILE *f = fopen("quartos.dat", "rb");
    if(!f){
        printf("Nao ha quartos cadastrados.\n");
        return -1;
    }

    Quarto q;

    while(fread(&q, sizeof(Quarto), 1, f)){
        if(q.capacidade >= qtd && q.status == 'D'){
            if(quartoDisponivel(q.numero, entrada, saida)){
                fclose(f);
                return q.numero;
            }
        }
    }

    fclose(f);
    return -1;
}

void cadastrarEstadia(){
    Estadia e;
    Cliente c;
    e.codigo = gerarCodigoEstadia();

    int codCliente, qtdHosp;
    printf("Codigo do cliente: ");
    scanf("%d", &codCliente);

    if(!buscarCliente(codCliente, &c)){
        printf("Cliente nao encontrado!\n");
        return;
    }

    printf("Quantidade de hospedes: ");
    scanf("%d", &qtdHosp);

    printf("Data de entrada (dia mes ano): ");
    scanf("%d %d %d", &e.entrada.dia, &e.entrada.mes, &e.entrada.ano);

    printf("Data de saida (dia mes ano): ");
    scanf("%d %d %d", &e.saida.dia, &e.saida.mes, &e.saida.ano);

    int numeroQuarto = encontrarQuarto(qtdHosp, e.entrada, e.saida);

    if(numeroQuarto == -1){
        printf("Nao ha quarto disponivel!\n");
        return;
    }

    e.numQuarto = numeroQuarto;
    e.codCliente = codCliente;
    e.diarias = calculaDiarias(e.entrada, e.saida);
    e.ativa = 'S';

    FILE *f = fopen("estadias.dat", "ab");
    fwrite(&e, sizeof(Estadia), 1, f);
    fclose(f);

    atualizarStatus(numeroQuarto, 'O');

    printf("Estadia cadastrada!\n");
    printf("Quarto reservado: %d\n", numeroQuarto);
    printf("Diarias: %d\n", e.diarias);
}

void finalizarEstadia(){
    int cod;
    printf("Codigo da estadia: ");
    scanf("%d", &cod);

    FILE *f = fopen("estadias.dat", "r+b");
    if(!f){
        printf("Nao ha estadias cadastradas.\n");
        return;
    }

    Estadia e;
    int encontrado = 0;

    while(fread(&e, sizeof(Estadia), 1, f)){
        if(e.codigo == cod && e.ativa == 'S'){
            encontrado = 1;

            Quarto q;
            if(!buscarQuarto(e.numQuarto, &q)){
                printf("Erro ao buscar quarto.\n");
                fclose(f);
                return;
            }

            float total = q.valor * e.diarias;
            printf("Valor total a pagar: R$ %.2f\n", total);

            e.ativa = 'N';

            fseek(f, -sizeof(Estadia), SEEK_CUR);
            fwrite(&e, sizeof(Estadia), 1, f);

            fclose(f);
            atualizarStatus(e.numQuarto, 'D');

            printf("Estadia finalizada!\n");
            return;
        }
    }

    fclose(f);

    if(!encontrado){
        printf("Estadia nao encontrada ou ja finalizada.\n");
    }
}

void estadiasPorCliente(){
    int opcao, cod;
    char nome[50];
    Cliente c;

    printf("Pesquisar cliente por: 1-Codigo 2-Nome: ");
    scanf("%d", &opcao);
    getchar();

    if(opcao == 1){
        printf("Codigo: ");
        scanf("%d", &cod);

        if(!buscarCliente(cod, &c)){
            printf("Cliente nao encontrado.\n");
            return;
        }

    } else {
        FILE *fc = fopen("clientes.dat", "rb");
        if(!fc){
            printf("Nao ha clientes cadastrados.\n");
            return;
        }

        printf("Nome: ");
        fgets(nome, 50, stdin);

        int achou = 0;
        while(fread(&c, sizeof(Cliente), 1, fc)){
            if(strstr(c.nome, nome)){
                cod = c.codigo;
                achou = 1;
                break;
            }
        }
        fclose(fc);

        if(!achou){
            printf("Cliente nao encontrado.\n");
            return;
        }
    }

    printf("\n--- ESTADIAS DE %s ---\n", c.nome);

    FILE *fe = fopen("estadias.dat", "rb");
    if(!fe){
        printf("Nenhuma estadia cadastrada.\n");
        return;
    }

    Estadia e;
    int achou = 0;

    while(fread(&e, sizeof(Estadia), 1, fe)){
        if(e.codCliente == cod){
            printf("\nEstadia: %d\nQuarto: %d\nEntrada: %02d/%02d/%04d\nSaida: %02d/%02d/%04d\nDiarias: %d\nAtiva: %s\n",
                e.codigo, e.numQuarto,
                e.entrada.dia, e.entrada.mes, e.entrada.ano,
                e.saida.dia, e.saida.mes, e.saida.ano,
                e.diarias, e.ativa=='S' ? "Sim" : "Nao");
            achou = 1;
        }
    }

    fclose(fe);

    if(!achou)
        printf("Nenhuma estadia encontrada para esse cliente.\n");
}

void pontosFidelidade(){
    int cod;
    printf("Codigo do cliente: ");
    scanf("%d", &cod);

    FILE *f = fopen("estadias.dat", "rb");
    if(!f){
        printf("Nao ha estadias cadastradas.\n");
        return;
    }

    Estadia e;
    int total = 0;

    while(fread(&e, sizeof(Estadia), 1, f)){
        if(e.codCliente == cod)
            total += e.diarias;
    }

    fclose(f);

    printf("Pontos de fidelidade: %d\n", total * 10);
}

// =====================================================================
// MENU PRINCIPAL
// =====================================================================

int main(){
    int op;

    do{
        printf("\n=== HOTEL DESCANSO GARANTIDO ===\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Cadastrar funcionario\n");
        printf("3 - Cadastrar quarto\n");
        printf("4 - Cadastrar estadia\n");
        printf("5 - Baixar estadia\n");
        printf("6 - Pesquisar cliente\n");
        printf("7 - Pesquisar funcionario\n");
        printf("8 - Mostrar estadias de cliente\n");
        printf("9 - Pontos de fidelidade\n");
        printf("0 - Sair\nOpcao: ");

        scanf("%d", &op);

        switch(op){
            case 1: cadastrarCliente(); break;
            case 2: cadastrarFuncionario(); break;
            case 3: cadastrarQuarto(); break;
            case 4: cadastrarEstadia(); break;
            case 5: finalizarEstadia(); break;
            case 6: pesquisarCliente(); break;
            case 7: pesquisarFuncionario(); break;
            case 8: estadiasPorCliente(); break;
            case 9: pontosFidelidade(); break;
        }

    } while(op != 0);

    return 0;
}
