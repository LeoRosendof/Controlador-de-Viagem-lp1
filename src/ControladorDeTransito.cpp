#include "ControladorDeTransito.hpp"
#include <iostream>

// OS vetores já iniciam vazios automaticamente
ControladorDeTransito::ControladorDeTransito() {}

// Limpa a memória quando o programa encerra
ControladorDeTransito::~ControladorDeTransito() {
    for (auto c : cidades) delete c;
    for (auto t : trajetos) delete t;
    for (auto tr : transportes) delete tr;
    for (auto p : passageiros) delete p;
    for (auto v : viagens) delete v;
}

// MÉTODOS AUXILIARES
Cidade* ControladorDeTransito::buscarCidade(std::string nome) {
    for (auto c : cidades) {
        if (c->getNome() == nome) return c;
    }
    return nullptr;
}

Transporte* ControladorDeTransito::buscarTransporte(std::string nome) {
    for (auto t : transportes) {
        if (t->getNome() == nome) return t;
    }
    return nullptr;
}

Passageiro* ControladorDeTransito::buscarPassageiro(std::string nome) {
    for (auto p : passageiros) {
        if (p->getNome() == nome) return p;
    }
    return nullptr;
}

// MÉTODOS DE CADASTRO
void ControladorDeTransito::cadastrarCidade(std::string nome) {
    if (buscarCidade(nome) == nullptr) {
        cidades.push_back(new Cidade(nome));
        std::cout << "[CADASTRO] Cidade '" << nome << "' registrada.\n";
    } else {
        std::cout << "[AVISO] Cidade '" << nome << "' ja existe.\n";
    }
}

void ControladorDeTransito::cadastrarTrajeto(std::string nomeOrigem, std::string nomeDestino, char tipo, int distancia) {
    Cidade* origem = buscarCidade(nomeOrigem);
    Cidade* destino = buscarCidade(nomeDestino);
    
    if (origem && destino) {
        trajetos.push_back(new Trajeto(origem, destino, tipo, distancia));
        std::cout << "[CADASTRO] Trajeto de " << nomeOrigem << " para " << nomeDestino << " registrado.\n";
    } else {
        std::cout << "[ERRO] Falha ao cadastrar trajeto. Cidades nao encontradas.\n";
    }
}

void ControladorDeTransito::cadastrarTransporte(std::string nome, char tipo, int capacidade, int velocidade, int distancia_entre_descansos, int tempo_de_descanso, std::string localAtual) {
    Cidade* local = buscarCidade(localAtual);
    if (local) {
        transportes.push_back(new Transporte(nome, tipo, capacidade, velocidade, distancia_entre_descansos, tempo_de_descanso, local));
        std::cout << "[CADASTRO] Transporte '" << nome << "' alocado em " << localAtual << ".\n";
    } else {
        std::cout << "[ERRO] Falha ao cadastrar transporte. Cidade base nao encontrada.\n";
    }
}

void ControladorDeTransito::cadastrarPassageiro(std::string nome, std::string localAtual) {
    Cidade* local = buscarCidade(localAtual);
    if (local) {
        passageiros.push_back(new Passageiro(nome, local));
        std::cout << "[CADASTRO] Passageiro '" << nome << "' localizado em " << localAtual << ".\n";
    } else {
        std::cout << "[ERRO] Falha ao cadastrar passageiro. Cidade nao encontrada.\n";
    }
}

// GESTÃO DE VIAGENS
void ControladorDeTransito::iniciarViagem(std::string nomeTransporte, std::vector<std::string> nomesPassageiros, std::string nomeOrigem, std::string nomeDestino) {
    Transporte* t = buscarTransporte(nomeTransporte);
    Cidade* origem = buscarCidade(nomeOrigem);
    Cidade* destino = buscarCidade(nomeDestino);
    
    if (!t || !origem || !destino) {
        std::cout << "[ERRO] Dados invalidos. Impossivel iniciar viagem.\n";
        return;
    }

    // Busca os passageiros pelas strings informadas e tenta embarcar
    std::vector<Passageiro*> passageirosValidos;
    for (std::string nomeP : nomesPassageiros) {
        Passageiro* p = buscarPassageiro(nomeP);
        if (p && p->getLocalAtual() == origem) {
            if (t->adicionarPassageiro(p)) {
                passageirosValidos.push_back(p);
            }
        } else {
            std::cout << "[AVISO] Passageiro '" << nomeP << "' nao esta na cidade de origem.\n";
        }
    }

    // Cria a viagem e adiciona ao vetor de controle
    Viagem* novaViagem = new Viagem(t, passageirosValidos, origem, destino);
    viagens.push_back(novaViagem);
    novaViagem->iniciarViagem();
}

void ControladorDeTransito::avancarHoras(int horas) {
    std::cout << "\n[SISTEMA] Avancando tempo em " << horas << " horas...\n";
    for (auto v : viagens) {
        v->avancarHoras(horas);
    }
}

void ControladorDeTransito::relatarEstado() {
    std::cout << "\n=== RELATORIO GERAL DO SISTEMA ===\n";
    if (viagens.empty()) {
        std::cout << "Nenhuma viagem registrada.\n";
    } else {
        for (auto v : viagens) {
            v->relatarEstado();
        }
    }
    std::cout << "==================================\n\n";
}