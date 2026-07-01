#include <iostream>
#include <vector>
#include <string>
#include <sstream> // Necessário para capturar a saída do cout
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include "ControladorDeTransito.hpp"

static void glfw_error_callback(int error, const char* description) {
    std::cerr << "Erro GLFW " << error << ": " << description << "\n";
}

int main() {
    ControladorDeTransito sistema;
    std::cout << "[SISTEMA] Carregando banco de dados...\n";
    sistema.carregarCidades("cidades.txt");
    sistema.carregarTrajetos("trajetos.txt");
    sistema.carregarTransportes("transportes.txt");
    sistema.carregarPassageiros("passageiros.txt");
    std::cout << "[OK] Dados carregados! Abra a janela grafica.\n\n";

    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) return 1;

    // 1. AUMENTANDO O TAMANHO DA JANELA DO WINDOWS PARA 1280x720
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Controlador de Viagens - Central", nullptr, nullptr);
    if (window == nullptr) return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); 

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    static char inputOrigem[128] = "";
    static char inputDestino[128] = "";
    static char inputFrota[128] = "";
    static char inputPassageiro[128] = "";
    static int inputHoras = 1;

    // Variavel que vai guardar o texto capturado para exibir na interface
    std::string terminalGUI = "Aguardando comandos...\n";

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // 2. AUMENTANDO O TAMANHO DO PAINEL DO IMGUI
        ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(900, 600), ImGuiCond_FirstUseEver);
        ImGui::Begin("Painel de Controle Central");

        // --- BOTAO 1: RELATAR ESTADO ---
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "1. Monitoramento da Frota");
        if (ImGui::Button("Gerar Relatorio", ImVec2(300, 30))) {
            std::stringstream buffer;
            std::streambuf* coutAntigo = std::cout.rdbuf(buffer.rdbuf()); // Redireciona o cout

            std::cout << ">>> ESTADO ATUAL DA FROTA E ROTAS <<<\n";
            sistema.relatarEstado();

            std::cout.rdbuf(coutAntigo); // Restaura o cout para o terminal preto
            terminalGUI = buffer.str();  // Salva o texto na nossa variavel
        }
        
        ImGui::Separator();

        // --- BOTAO 2: NOVA VIAGEM ---
        ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 1.0f), "2. Planejar Nova Viagem");
        ImGui::InputText("Origem", inputOrigem, IM_ARRAYSIZE(inputOrigem));
        ImGui::InputText("Destino", inputDestino, IM_ARRAYSIZE(inputDestino));
        ImGui::InputText("Frota", inputFrota, IM_ARRAYSIZE(inputFrota));
        ImGui::InputText("Passageiro", inputPassageiro, IM_ARRAYSIZE(inputPassageiro));
        
        if (ImGui::Button("Iniciar Viagem", ImVec2(200, 30))) {
            std::stringstream buffer;
            std::streambuf* coutAntigo = std::cout.rdbuf(buffer.rdbuf());

            std::vector<std::string> listaPassageiros = { std::string(inputPassageiro) };
            std::cout << ">>> INICIANDO NOVA VIAGEM <<<\n";
            sistema.iniciarViagem(std::string(inputFrota), listaPassageiros, std::string(inputOrigem), std::string(inputDestino));

            std::cout.rdbuf(coutAntigo);
            terminalGUI = buffer.str();
        }

        ImGui::Separator();

        // --- BOTAO 3: AVANCAR TEMPO ---
        ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "3. Maquina do Tempo");
        ImGui::SliderInt("Horas", &inputHoras, 1, 24);
        
        if (ImGui::Button("Avancar Tempo", ImVec2(200, 30))) {
            std::stringstream buffer;
            std::streambuf* coutAntigo = std::cout.rdbuf(buffer.rdbuf());

            std::cout << ">>> AVANCANDO TEMPO <<<\n";
            sistema.avancarHoras(inputHoras);

            std::cout.rdbuf(coutAntigo);
            terminalGUI = buffer.str();
        }

        // 3. A CAIXA DE TEXTO DO TERMINAL INTEGRADO
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.0f, 1.0f), "Terminal de Saida:");
        
        // Cria uma caixa com barra de rolagem para os relatorios
        ImGui::BeginChild("ConsoleVisual", ImVec2(0, 250), true);
        ImGui::TextUnformatted(terminalGUI.c_str());
        ImGui::EndChild();

        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.15f, 0.15f, 0.15f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}