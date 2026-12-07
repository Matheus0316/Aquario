#include "peixe.h"
#include <GL/glut.h>
#include <math.h>

/* Modelos do peixe controlável, dos dois peixes autônomos e das rações. */

/* Desenha uma porção de ração esférica com aparência dourada e brilhante. */
static void desenhar_pellet_racao(float raio) {
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glColor3f(1.0f, 0.82f, 0.15f); /* Amarelo dourado */

    /* Especularidade do pellet sob iluminação Phong */
    GLfloat mat_spec[] = { 1.0f, 1.0f, 0.8f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 50.0f);

    glutSolidSphere(raio, 14, 14);
    glPopAttrib();
}

/* Desenha um peixe pequeno na posição/orientação recebidas e anima as nadadeiras. */
static void desenhar_peixe_pequeno(float x, float y, float z, float angulo,
                                   float tempo, const GLfloat corpo[3],
                                   const GLfloat nadadeiras[3]) {
    /* Oscila a cauda e a nadadeira lateral para dar a impressão de nado. */
    float cauda = sinf(tempo * 1.7f) * 24.0f;
    float nadar = sinf(tempo * 2.1f) * 16.0f;

    /* Restaura cor e material ao terminar para não afetar os outros objetos. */
    glPushAttrib(GL_CURRENT_BIT | GL_LIGHTING_BIT);
    /* Brilho suave para combinar com a iluminação do aquário. */
    GLfloat especular[] = {0.75f, 0.85f, 0.95f, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 55.0f);

    /* Posiciona, orienta na direção do movimento e reduz o modelo. */
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(angulo, 0.0f, 1.0f, 0.0f);
    glScalef(0.46f, 0.46f, 0.46f);

    /* Corpo ovalado */
    glPushMatrix();
    glColor3fv(corpo);
    glScalef(0.95f, 0.48f, 0.36f);
    glutSolidSphere(1.0, 18, 16);
    glPopMatrix();

    /* Barriga clara */
    glPushMatrix();
    glColor3f(0.94f, 0.91f, 0.72f);
    glTranslatef(0.02f, -0.16f, 0.0f);
    glScalef(0.62f, 0.24f, 0.30f);
    glutSolidSphere(1.0, 14, 12);
    glPopMatrix();

    /* Nadadeira dorsal */
    glPushMatrix();
    glColor3fv(nadadeiras);
    glTranslatef(-0.05f, 0.40f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCone(0.30, 0.46, 10, 5);
    glPopMatrix();

    /* Nadadeira lateral */
    glPushMatrix();
    glColor3fv(nadadeiras);
    glTranslatef(-0.02f, -0.02f, 0.31f);
    glRotatef(nadar, 0.0f, 1.0f, 0.0f);
    glScalef(0.28f, 0.10f, 0.035f);
    glutSolidSphere(1.0, 12, 10);
    glPopMatrix();

    /* Cauda articulada */
    glPushMatrix();
    glTranslatef(-0.86f, 0.0f, 0.0f);
    glRotatef(cauda, 0.0f, 1.0f, 0.0f);
    glColor3fv(nadadeiras);
    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.62f, 0.42f, 0.0f);
    glVertex3f(-0.62f, -0.42f, 0.0f);
    glEnd();
    glPopMatrix();

    /* Olhos */
    glColor3f(0.04f, 0.06f, 0.08f);
    glPushMatrix();
    glTranslatef(0.67f, 0.15f, 0.27f);
    glutSolidSphere(0.075, 10, 10);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.67f, 0.15f, -0.27f);
    glutSolidSphere(0.075, 10, 10);
    glPopMatrix();

    glPopMatrix(); /* Restaura a matriz usada pelo restante da cena. */
    glPopAttrib(); /* Devolve os atributos de iluminação e cor anteriores. */
}

/* Calcula as posições dos dois peixes decorativos em órbitas elípticas. */
static void peixinhos_desenhar(float tempo) {
    /* A fase cresce com o tempo e move cada peixe ao longo de sua órbita. */
    const float velocidade_orbita = 0.04f;
    const float fase_a = tempo * velocidade_orbita;
    const float fase_b = fase_a + 2.3f;
    const float graus_por_radiano = 57.2957795f;
    /* Cada peixe recebe uma paleta própria para ser fácil distingui-los. */
    const GLfloat corpo_a[] = {0.15f, 0.76f, 0.88f};
    const GLfloat nadadeiras_a[] = {0.05f, 0.43f, 0.68f};
    const GLfloat corpo_b[] = {1.0f, 0.66f, 0.16f};
    const GLfloat nadadeiras_b[] = {0.88f, 0.30f, 0.08f};

    /* Posição do peixe azul e derivadas da órbita para apontá-lo na tangente. */
    float x_a = -4.7f + 2.3f * cosf(fase_a);
    float y_a = 1.4f + 0.42f * sinf(fase_a * 1.6f);
    float z_a = 1.4f + 1.9f * sinf(fase_a);
    float dx_a = -2.3f * sinf(fase_a);
    float dz_a = 1.9f * cosf(fase_a);
    float angulo_a = atan2f(-dz_a, dx_a) * graus_por_radiano;

    /* A órbita e a altura diferentes mantêm os peixes afastados entre si. */
    float x_b = 4.7f + 2.3f * cosf(fase_b);
    float y_b = 0.4f + 0.48f * sinf(fase_b * 1.4f);
    float z_b = -1.4f + 1.9f * sinf(fase_b);
    float dx_b = -2.3f * sinf(fase_b);
    float dz_b = 1.9f * cosf(fase_b);
    float angulo_b = atan2f(-dz_b, dx_b) * graus_por_radiano;

    desenhar_peixe_pequeno(x_a, y_a, z_a, angulo_a, tempo,
                           corpo_a, nadadeiras_a);
    desenhar_peixe_pequeno(x_b, y_b, z_b, angulo_b, tempo + 1.3f,
                           corpo_b, nadadeiras_b);
}

/* Desenha as rações ativas, o peixe controlável e os dois peixes autônomos. */
void peixe_desenhar(const EstadoAquario *e) {
    /* --- 1. Renderização das Rações Caindo / Flutuando no Aquário --- */
    for (int i = 0; i < MAX_RACOES; i++) {
        if (e->racoes[i].ativa) {
            glPushMatrix();
            glTranslatef(e->racoes[i].x, e->racoes[i].y, e->racoes[i].z);
            desenhar_pellet_racao(0.25f);
            glPopMatrix();
        }
    }

    /* --- 2. Modelagem Hierárquica do Peixe --- */
    glPushMatrix();

    /* Posição e orientação global do peixe no tanque */
    glTranslatef(e->peixe_x, e->peixe_y, e->peixe_z);
    glRotatef(e->peixe_angulo, 0.0f, 1.0f, 0.0f);

    /* Ângulo de oscilação senoidal das partes móveis */
    float angulo_cauda = sinf(e->tempo_nado) * 28.0f;
    float angulo_barbatana = sinf(e->tempo_nado * 1.5f) * 20.0f;

    /* Configuração de material Phong brilhante para as escamas do peixe */
    GLfloat peixe_spec[] = { 0.8f, 0.8f, 0.9f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, peixe_spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 70.0f);

    /* --- Nó Raiz: Corpo do Peixe --- */
    glPushMatrix();
    glColor3f(1.0f, 0.45f, 0.10f); /* Cor de peixe-palhaço laranja vibrante */
    glScalef(1.2f, 0.65f, 0.35f);  /* Alongado em X, esbelto em Z */
    glutSolidSphere(1.0, 24, 24);
    glPopMatrix();

    /* Faixas claras sobrepostas ao corpo formam o padrão do peixe-palhaço. */
    glPushMatrix();
    glColor3f(0.95f, 0.95f, 0.98f);
    glScalef(0.32f, 0.67f, 0.36f);
    glutSolidSphere(1.0, 18, 18);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.65f, 0.0f, 0.0f);
    glColor3f(0.95f, 0.95f, 0.98f);
    glScalef(0.22f, 0.52f, 0.28f);
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();

    /* Olhos em ambos os lados do modelo para continuarem visíveis ao girar. */
    glColor3f(0.08f, 0.08f, 0.08f);
    glPushMatrix();
    glTranslatef(0.75f, 0.22f, 0.28f);
    glutSolidSphere(0.09, 12, 12);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.75f, 0.22f, -0.28f);
    glutSolidSphere(0.09, 12, 12);
    glPopMatrix();

    /* Pequena bolha ou efeito na boca */
    glPushMatrix();
    glColor3f(1.0f, 0.3f, 0.15f);
    glTranslatef(1.22f, 0.0f, 0.0f);
    glScalef(0.15f, 0.15f, 0.15f);
    glutSolidTorus(0.3, 0.6, 10, 10);
    glPopMatrix();

    /* --- Nó Filho: Nadadeira Dorsal (Topo) --- */
    glPushMatrix();
    glColor3f(0.95f, 0.35f, 0.05f);
    glTranslatef(-0.1f, 0.6f, 0.0f);
    glRotatef(15.0f, 0.0f, 0.0f, 1.0f);
    glScalef(0.5f, 0.25f, 0.05f);
    glutSolidCone(0.5, 0.85, 12, 6);
    glPopMatrix();

    /* --- Nós Filhos: Nadadeiras Laterais Peitorais --- */
    /* Nadadeira Direita (+Z) */
    glPushMatrix();
    glColor3f(1.0f, 0.52f, 0.15f);
    glTranslatef(0.2f, -0.1f, 0.35f);
    glRotatef(angulo_barbatana + 25.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.35f, 0.15f, 0.05f);
    glutSolidSphere(1.0, 12, 12);
    glPopMatrix();

    /* Nadadeira Esquerda (-Z) */
    glPushMatrix();
    glColor3f(1.0f, 0.52f, 0.15f);
    glTranslatef(0.2f, -0.1f, -0.35f);
    glRotatef(-angulo_barbatana - 25.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.35f, 0.15f, 0.05f);
    glutSolidSphere(1.0, 12, 12);
    glPopMatrix();

    /* --- Nó Filho: Cauda Articulada (Base e Barbatana Caudal) --- */
    glPushMatrix();
    /* Articulação da cauda no quadril (-X) */
    glTranslatef(-1.15f, 0.0f, 0.0f);
    glRotatef(angulo_cauda, 0.0f, 1.0f, 0.0f);

    /* Haste caudal */
    glColor3f(0.95f, 0.40f, 0.08f);
    glPushMatrix();
    glScalef(0.4f, 0.3f, 0.15f);
    glutSolidSphere(0.6, 14, 14);
    glPopMatrix();

    /* Leque final da barbatana */
    glPushMatrix();
    glTranslatef(-0.45f, 0.0f, 0.0f);
    glRotatef(-angulo_cauda * 0.45f, 0.0f, 1.0f, 0.0f);
    glColor3f(1.0f, 0.32f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(-0.80f, 0.60f, 0.0f);
    glVertex3f(-0.80f, -0.60f, 0.0f);
    glEnd();
    glPopMatrix();

    glPopMatrix(); /* Fim da cauda */

    glPopMatrix(); /* Fim do peixe */

    /* Dois peixinhos decorativos nadam em trajetórias independentes. */
    peixinhos_desenhar(e->tempo_nado);
}
