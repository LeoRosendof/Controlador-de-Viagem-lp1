#include <iostream>
#include <vector>
#include "Cidade.hpp"
#include "Passageiro.hpp"
#include "Transporte.hpp"
#include "Viagem.hpp"

int main() {
    // 1. Criando as Cidades
    Cidade natal("Natal");
    Cidade caico("Caico");

    // 2. Criando o Transporte posicionado em Natal
    Transporte onibus("Viacao Serido", 'T', 40, 80, 200, 1, &natal);

    // 3. Criando Passageiros e embarcando
    Passageiro p1("Leonardo", &natal);
    Passageiro p2("Maria", &natal);
    
    onibus.adicionarPassageiro(&p1);
    onibus.adicionarPassageiro(&p2);

    // Criando a lista de passageiros exigida pelo construtor da Viagem
    std::vector<Passageiro*> passageirosDaViagem = {&p1, &p2};

    // 4. Configurando a Viagem
    Viagem viagemParaCaico(&onibus, passageirosDaViagem, &natal, &caico);

    std::cout << "====================================================\n";
    std::cout << "           TESTE DA CLASSE VIAGEM                   \n";
    std::cout << "====================================================\n\n";

    std::cout << "--- STATUS ANTES DA PARTIDA ---\n";
    viagemParaCaico.relatarEstado();
    std::cout << "Localizacao do onibus: "
              << (onibus.getLocalAtual() ? onibus.getLocalAtual()->getNome() : "Em transito") << "\n\n";

    // 5. Iniciando a Viagem
    std::cout << "--- INICIANDO A VIAGEM ---\n";
    viagemParaCaico.iniciarViagem();
    
    std::cout << "\n--- STATUS APOS PARTIDA ---\n";
    viagemParaCaico.relatarEstado();
    std::cout << "Localizacao do onibus: "
              << (onibus.getLocalAtual() ? onibus.getLocalAtual()->getNome() : "Em transito") << "\n";
    std::cout << "Localizacao do passageiro " << p1.getNome() << ": "
              << (p1.getLocalAtual() ? p1.getLocalAtual()->getNome() : "Em transito") << "\n\n";

    // 6. Avancando o tempo
    std::cout << "--- AVANCANDO O TEMPO EM 3 HORAS ---\n";
    viagemParaCaico.avancarHoras(3);
    viagemParaCaico.relatarEstado();

    std::cout << "\n====================================================\n";

    return 0;
}