#include <iostream>
#include "Cidade.hpp"
#include "Passageiro.hpp"

int main() {
    Cidade natal("Natal");
    Passageiro fulano("Leonardo", &natal);

    std::cout << "Passageiro cadastrado: " << fulano.getNome() << std::endl;
    std::cout << "Localizacao atual: " << fulano.getLocalAtual()->getNome() << std::endl;

    return 0;
}