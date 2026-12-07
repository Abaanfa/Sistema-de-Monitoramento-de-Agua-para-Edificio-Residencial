
#include <stdio.h>
#include <stdlib.h>

#define NUM_APARTAMENTOS 12
#define CAPACIDADE 5000.0

// Estrutura do reservatorio
struct Reservatorio {
    float capacidade;
    float volumeAtual;
};
// Estrutura dos apartamentos
struct Apartamento {
    int numero;
    float disponibilidade;
};
// Estrutura das fontes de abastecimento
struct Abastecimento {
    int ultimoAbastecimentoRede;
    int ultimoAbastecimentoCaminhao;
    float totalRede;
    float totalCaminhao;
};
// Estrutura do hidrometro instalado na saida
struct Hidrometro {
    float leituraAnterior;
    float leituraAtual;
    float consumoDiario;
};
// Classificacao do nivel do reservatorio
enum Estado {
    CRITICO,
    BAIXO,
    NORMAL
};
// Atualiza o volume do reservatorio por referencia
int atualizarReservatorio(struct Reservatorio *r,
                          float rede, float caminhao,
                          float consumo) {
    float novoVolume;
    novoVolume = r->volumeAtual + rede
                 + caminhao - consumo;
    // Verifica os limites do reservatorio
    if (novoVolume < 0 || novoVolume > r->capacidade) {
        return 0;
    }
    // Atualiza o volume armazenado
    r->volumeAtual = novoVolume;
    return 1;
}

// Calcula a disponibilidade por apartamento
void atualizarApartamentos(struct Apartamento apt[],
                           struct Reservatorio r) {
    int i;
    for (i = 0; i < NUM_APARTAMENTOS; i++) {

        apt[i].disponibilidade =
            r.volumeAtual / NUM_APARTAMENTOS;
    }
}
// Identifica a situacao do reservatorio
enum Estado identificarEstado(struct Reservatorio r) {
    float percentual;
    percentual = (r.volumeAtual / r.capacidade) * 100;
    if (percentual <= 20) {
        return CRITICO;
    }
    else if (percentual <= 50) {
        return BAIXO;
    }
    else {
        return NORMAL;
    }
}
// Consulta o reservatorio
void consultarReservatorio(struct Reservatorio r) {
    float percentual;
    percentual = (r.volumeAtual / r.capacidade) * 100;
    printf("\n====== RESERVATORIO ======\n");
    printf("Capacidade: %.2f litros\n", r.capacidade);
    printf("Volume atual: %.2f litros\n", r.volumeAtual);
    printf("Ocupacao: %.2f%%\n", percentual);
    switch (identificarEstado(r)) {
        case CRITICO:
            printf("ALERTA: NIVEL CRITICO!\n");
            break;
        case BAIXO:
            printf("ATENCAO: NIVEL BAIXO!\n");
            break;
        case NORMAL:
            printf("Nivel normal.\n");
            break;
    }
}
// Consulta a disponibilidade dos apartamentos
void consultarApartamentos(struct Apartamento apt[]) {
    int i;
    printf("\n====== DISPONIBILIDADE POR APARTAMENTO ======\n");
    for (i = 0; i < NUM_APARTAMENTOS; i++) {
        printf("Apartamento %02d: %.2f litros\n",
               apt[i].numero,
               apt[i].disponibilidade);
    }
}
// Consulta o tempo desde o ultimo abastecimento
void consultarAbastecimento(struct Abastecimento a,
                            int dia) {
    printf("\n====== ULTIMO ABASTECIMENTO ======\n");
    if (a.ultimoAbastecimentoRede == 0) {
        printf("Rede publica: sem registro.\n");
    }
    else {
        printf("Rede publica: ha %d dias.\n",
               dia - a.ultimoAbastecimentoRede);
    }
    if (a.ultimoAbastecimentoCaminhao == 0) {
        printf("Caminhao-pipa: sem registro.\n");
    }
    else {
        printf("Caminhao-pipa: ha %d dias.\n",
               dia - a.ultimoAbastecimentoCaminhao);
    }
}
// Salva os dados do monitoramento em arquivo
void salvarHistorico(int dia, float rede,
                     float caminhao, float leitura,
                     float consumo, float volume) {
    FILE *arquivo;
    arquivo = fopen("historico.txt", "a");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    fprintf(arquivo, "\n========== DIA %d ==========\n", dia);
    fprintf(arquivo, "Entrada da rede: %.2f litros\n", rede);
    fprintf(arquivo, "Entrada do caminhao: %.2f litros\n",
            caminhao);
    fprintf(arquivo, "Leitura do hidrometro: %.2f litros\n",
            leitura);
    fprintf(arquivo, "Consumo diario: %.2f litros\n", consumo);
    fprintf(arquivo, "Volume final: %.2f litros\n", volume);
    fprintf(arquivo, "Disponibilidade por apartamento: %.2f litros\n",
            volume / NUM_APARTAMENTOS);
    fprintf(arquivo, "============================\n");
    fclose(arquivo);
    printf("Historico salvo com sucesso!\n");
}
// Consulta o historico
void consultarHistorico() {
    FILE *arquivo;
    char linha[200];
    arquivo = fopen("historico.txt", "r");
    if (arquivo == NULL) {
        printf("Nenhum historico encontrado!\n");
        return;
    }
    printf("\n====== HISTORICO ======\n");
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        printf("%s", linha);
    }
    fclose(arquivo);
}
// Funcao principal
int main() {
    struct Reservatorio reservatorio;
    struct Abastecimento abastecimento;
    struct Hidrometro hidrometro;
    struct Apartamento *apartamentos;
    int opcao;
    int dia = 0;
    int i;
    float rede;
    float caminhao;
    float consumo;
    // Alocacao dinamica de memoria
    apartamentos = (struct Apartamento *)
        malloc(NUM_APARTAMENTOS * sizeof(struct Apartamento));
    if (apartamentos == NULL) {
        printf("Erro na alocacao de memoria!\n");
        return 1;
    }
    // Configuracao inicial do reservatorio
    reservatorio.capacidade = CAPACIDADE;
    printf("====== MONITORAMENTO DE AGUA ======\n");
    printf("Volume inicial do reservatorio: ");
    if (scanf("%f", &reservatorio.volumeAtual) != 1 ||
        reservatorio.volumeAtual < 0 ||
        reservatorio.volumeAtual > reservatorio.capacidade) {
        printf("Volume inicial invalido!\n");
        free(apartamentos);
        return 1;
    }
    // Configuracao inicial do hidrometro
    printf("Leitura inicial do hidrometro (litros): ");

    if (scanf("%f", &hidrometro.leituraAnterior) != 1 ||
        hidrometro.leituraAnterior < 0) {
        printf("Leitura invalida!\n");
        free(apartamentos);
        return 1;
    }

    // Inicializacao das fontes
    abastecimento.ultimoAbastecimentoRede = 0;
    abastecimento.ultimoAbastecimentoCaminhao = 0;
    abastecimento.totalRede = 0;
    abastecimento.totalCaminhao = 0;

    // Inicializacao dos apartamentos
    for (i = 0; i < NUM_APARTAMENTOS; i++) {
        apartamentos[i].numero = i + 1;
        apartamentos[i].disponibilidade =
            reservatorio.volumeAtual / NUM_APARTAMENTOS;
    }

    // Menu principal
    do {

        printf("\n====================================\n");
        printf(" SISTEMA DE MONITORAMENTO DE AGUA\n");
        printf("       EDIFICIO RESIDENCIAL\n");
        printf("====================================\n");
        printf("Dia de monitoramento: %d\n", dia + 1);
        printf("\n1 - Consultar reservatorio\n");
        printf("2 - Consultar disponibilidade dos apartamentos\n");
        printf("3 - Registrar monitoramento diario\n");
        printf("4 - Consultar ultimo abastecimento\n");
        printf("5 - Consultar historico\n");
        printf("0 - Encerrar sistema\n");

        printf("\nEscolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {

            printf("Entrada invalida!\n");

            free(apartamentos);
            return 1;
        }

        switch (opcao) {

            case 1:
                consultarReservatorio(reservatorio);
                break;

            case 2:
                atualizarApartamentos(apartamentos,
                                      reservatorio);
                consultarApartamentos(apartamentos);
                break;

            case 3:
                printf("\n====== MONITORAMENTO DIARIO ======\n");
                // Entrada da rede publica
                printf("Agua recebida da rede (litros): ");
                if (scanf("%f", &rede) != 1 || rede < 0) {
                    printf("Valor invalido!\n");
                    break;
                }
                // Entrada do caminhao-pipa
                printf("Agua recebida do caminhao-pipa (litros): ");
                if (scanf("%f", &caminhao) != 1 ||
                    caminhao < 0) {
                    printf("Valor invalido!\n");
                    break;
                }
                // Nova leitura do hidrometro
                printf("Nova leitura do hidrometro (litros): ");
                if (scanf("%f", &hidrometro.leituraAtual) != 1 ||
                    hidrometro.leituraAtual <
                    hidrometro.leituraAnterior) {
                    printf("Leitura invalida!\n");
                    break;
                }
                // Calcula o consumo pela diferenca das leituras
                consumo = hidrometro.leituraAtual -
                          hidrometro.leituraAnterior;
                printf("\nConsumo do edificio: %.2f litros\n",
                       consumo);
                // Verifica o balanco hidrico
                if (atualizarReservatorio(
                    &reservatorio, rede, caminhao, consumo)) {
                    // Atualiza o dia
                    dia++;
                    // Registra o abastecimento da rede
                    if (rede > 0) {
                        abastecimento.ultimoAbastecimentoRede = dia;
                    }
                    // Registra o abastecimento do caminhao
                    if (caminhao > 0) {
                        abastecimento.ultimoAbastecimentoCaminhao = dia;
                    }
                    // Atualiza os totais recebidos
                    abastecimento.totalRede += rede;
                    abastecimento.totalCaminhao += caminhao;
                    // Atualiza a leitura anterior
                    hidrometro.leituraAnterior =
                        hidrometro.leituraAtual;
                    // Atualiza os apartamentos
                    atualizarApartamentos(apartamentos,
                                          reservatorio);
                    printf("\nMonitoramento registrado!\n");
                    consultarReservatorio(reservatorio);
                    consultarApartamentos(apartamentos);
                    // Salva o historico
                    salvarHistorico(dia, rede, caminhao,
                                    hidrometro.leituraAtual,
                                    consumo,
                                    reservatorio.volumeAtual);
                }
                else {
                    printf("\nERRO NO BALANCO HIDRICO!\n");
                    printf("Volume insuficiente ou capacidade excedida.\n");
                    printf("O registro nao foi confirmado.\n");
                }
                break;

            case 4:
                consultarAbastecimento(abastecimento, dia);
                break;

            case 5:
                consultarHistorico();
                break;

            case 0:
                printf("\nEncerrando o sistema...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);
    // Libera a memoria alocada
    free(apartamentos);
    return 0;
}
