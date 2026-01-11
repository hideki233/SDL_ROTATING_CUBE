
#include <SDL.h>
#include <stdio.h>
#include    <math.h>
#include <stdbool.h>


const int largura_janela = 800;
const int altura_janela = 600;
const float tamanho_cubo = 100.0f;
SDL_Vertex vert(float x, float y, Uint8 r, Uint8 g, Uint8 b);


void desenharCubo(SDL_Renderer* renderer, float angulo) {
    // Coordenadas dos vértices do cubo
    float vertices[8][3] = {
        {-tamanho_cubo, -tamanho_cubo, -tamanho_cubo},
        {-tamanho_cubo, tamanho_cubo, -tamanho_cubo},
        {tamanho_cubo, tamanho_cubo, -tamanho_cubo},
        {tamanho_cubo, -tamanho_cubo, -tamanho_cubo},
        {-tamanho_cubo, -tamanho_cubo, tamanho_cubo},
        {-tamanho_cubo, tamanho_cubo, tamanho_cubo},
        {tamanho_cubo, tamanho_cubo, tamanho_cubo},
        {tamanho_cubo, -tamanho_cubo, tamanho_cubo}
    };

	// Rotacao em torno do eixo x
    for (int i = 0; i < 8; ++i) {
        float y = vertices[i][1];
        float z = vertices[i][2];
        vertices[i][1] = y * cosf(angulo) - z * sinf(angulo);
        vertices[i][2] = y * sinf(angulo) + z * cosf(angulo);
    }
    // Rotação em torno do eixo z
    for (int i = 0; i < 8; ++i) {
        float x = vertices[i][0];
        float y = vertices[i][1];
		vertices[i][0] = x * cosf(angulo) - y * sinf(angulo);
		vertices[i][1] = x * sinf(angulo) + y * cosf(angulo);
    }

    int direita[4] = { 3, 7, 6, 2 };
    int topo[4] = { 1, 2, 6, 5 };
    int frente[4] = { 4, 5, 6, 7 };
    int tras[4] = { 0, 3, 2, 1 };
    int esquerda[4] = { 0, 1, 5, 4 };
    int base[4] = { 0, 4, 7, 3 };


    SDL_Vertex face[4];
    int* face_pintando[6] = { direita, topo, frente, tras, esquerda, base }; // Face uma variavel para escolher qual face pintar

    for (int f = 0; f < 6; ++f) {
        int* face_atual = face_pintando[f];
        for (int i = 0; i < 4; ++i) {
            int cor = i * 20 + 50; // Variação de cor para cada vértice
            int v = face_atual[i];
            face[i] = vert(vertices[v][0] + largura_janela / 2,
                vertices[v][1] + altura_janela / 2,
                cor - 50, cor + 100, cor + 70);
        }
        int indices[6] = {
               0, 1, 2,
               0, 2, 3
        };

        SDL_RenderGeometry(renderer, NULL, face, 4, indices, 6);
    }

    // Desenhar as linhas do cubo
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);  // Cor branca
    for (int i = 0; i < 4; ++i) {
        SDL_RenderDrawLine(renderer, vertices[i][0] + largura_janela / 2, vertices[i][1] + altura_janela / 2,
            vertices[(i + 1) % 4][0] + largura_janela / 2, vertices[(i + 1) % 4][1] + altura_janela / 2);

        SDL_RenderDrawLine(renderer, vertices[i + 4][0] + largura_janela / 2, vertices[i + 4][1] + altura_janela / 2,
            vertices[((i + 1) % 4) + 4][0] + largura_janela / 2, vertices[((i + 1) % 4) + 4][1] + altura_janela / 2);

        SDL_RenderDrawLine(renderer, vertices[i][0] + largura_janela / 2, vertices[i][1] + altura_janela / 2,
            vertices[i + 4][0] + largura_janela / 2, vertices[i + 4][1] + altura_janela / 2);
    }


}
   SDL_Vertex vert(float x, float y, Uint8 r, Uint8 g, Uint8 b) {
        SDL_Vertex v;
        v.position.x = x;
        v.position.y = y;
        v.color.r = r;
        v.color.g = g;
        v.color.b = b;
        v.color.a = 255;
        return v;
    }
int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window* window = SDL_CreateWindow("Hello SDL3",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800, 600,
        SDL_WINDOW_SHOWN);
    if (window == NULL) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if(renderer == NULL) {
        SDL_DestroyWindow(window);
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
	}
    
    float angulo = 0.0f;
    bool executanto = true;

    SDL_Event evento;
    while (executanto) {
        while (SDL_PollEvent(&evento) != 0) {
            if (evento.type == SDL_QUIT) {
				executanto = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        desenharCubo(renderer, angulo);

        SDL_RenderPresent(renderer);

        angulo += 0.01f;

        SDL_Delay(16); // Aproximadamente 60 FPS
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
  
    
}	