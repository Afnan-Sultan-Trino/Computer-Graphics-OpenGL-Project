#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;

// ---------------------------- GLOBAL SCENE CONTROL ----------------------------
int currentScene = 1;          // 1: Trino, 2: Momi, 3: Rayean
const int W = 1000;
const int H = 650;

// -----------------------------------------------------------------------------
// 1. TRINO's SCENE – Village Fair (stalls, Ferris wheel, boat, people, etc.)
// -----------------------------------------------------------------------------
namespace Trino {
    float wheelAngle = 0.0f;
    float boatX = 300;
    float cloud1X = 150, cloud2X = 700, cloud3X = 500;
    float peopleOffset = 0.0f;
    bool isNight = false;

    void drawCircle(float cx, float cy, float r) {
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(cx, cy);
            for (int i = 0; i <= 40; i++) {
                float a = 2.0f * 3.14159f * i / 40;
                glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
            }
        glEnd();
    }

    void drawRect(float x, float y, float w, float h) {
        glBegin(GL_QUADS);
            glVertex2f(x, y);
            glVertex2f(x + w, y);
            glVertex2f(x + w, y + h);
            glVertex2f(x, y + h);
        glEnd();
    }

    void drawString(float x, float y, const char* str) {
        glRasterPos2f(x, y);
        for (int i = 0; str[i]; i++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, str[i]);
    }

    void display() {
        // Sky
        if (isNight) glColor3f(0.05f, 0.05f, 0.20f);
        else glColor3f(0.53f, 0.81f, 0.98f);
        drawRect(0, 300, W, H - 300);

        // Sun / Moon
        if (!isNight) {
            glColor3f(1.0f, 0.92f, 0.10f);
            drawCircle(650, 570, 35);
            glColor3f(1.0f, 0.70f, 0.00f);
            glLineWidth(2.0f);
            glBegin(GL_LINES);
                for (int i = 0; i < 8; i++) {
                    float a = i * 3.14159f / 4.0f;
                    glVertex2f(650 + 40 * cosf(a), 570 + 40 * sinf(a));
                    glVertex2f(650 + 55 * cosf(a), 570 + 55 * sinf(a));
                }
            glEnd();
        } else {
            glColor3f(0.95f, 0.95f, 0.85f);
            drawCircle(750, 570, 30);
            glColor3f(0.7f, 0.7f, 0.5f);
            drawCircle(747, 565, 17);
        }

        // Clouds
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCircle(cloud1X, 580, 25); drawCircle(cloud1X+30,570,28);
        drawCircle(cloud1X-30,570,22); drawCircle(cloud1X,560,20);
        drawCircle(cloud2X, 560, 30); drawCircle(cloud2X+40,550,28);
        drawCircle(cloud2X-40,550,26); drawCircle(cloud2X,540,24); drawCircle(cloud2X+30,565,22);
        drawCircle(cloud3X, 600, 22); drawCircle(cloud3X+30,590,25);
        drawCircle(cloud3X-30,590,20); drawCircle(cloud3X,580,18);

        // Mountains
        glColor3f(0.30f, 0.55f, 0.30f);
        glBegin(GL_TRIANGLES); glVertex2f(100,420); glVertex2f(270,470); glVertex2f(350,420); glEnd();
        glColor3f(0.16f, 0.28f, 0.16f);
        glBegin(GL_TRIANGLES); glVertex2f(100,420); glVertex2f(270,470); glVertex2f(160,420); glEnd();
        glColor3f(0.40f, 0.65f, 0.35f);
        glBegin(GL_TRIANGLES); glVertex2f(300,420); glVertex2f(405,480); glVertex2f(520,420); glEnd();
        glColor3f(0.14f, 0.23f, 0.13f);
        glBegin(GL_TRIANGLES); glVertex2f(300,420); glVertex2f(405,480); glVertex2f(350,420); glEnd();
        glColor3f(0.27f, 0.46f, 0.62f);
        glBegin(GL_TRIANGLES); glVertex2f(520,420); glVertex2f(605,480); glVertex2f(720,420); glEnd();
        glColor3f(0.05f, 0.23f, 0.38f);
        glBegin(GL_TRIANGLES); glVertex2f(520,420); glVertex2f(605,480); glVertex2f(500,432); glEnd();

        // Riverside bank
        glColor3f(0.39f,0.69f,0.08f);
        glBegin(GL_QUADS); glVertex2f(0,405); glVertex2f(1000,405); glVertex2f(1000,420); glVertex2f(0,420); glEnd();

        // River
        glColor3f(0.02f,0.59f,0.76f);
        glBegin(GL_QUADS); glVertex2f(0,320); glVertex2f(1000,320); glVertex2f(1000,405); glVertex2f(0,405); glEnd();

        // Boat
        glColor3f(0.4f,0.21f,0.04f);
        glBegin(GL_QUADS);
            glVertex2f(boatX,380); glVertex2f(boatX+100,380);
            glVertex2f(boatX+115,395); glVertex2f(boatX-15,395);
        glEnd();
        glColor3f(0.12f,0.07f,0.0f);
        glBegin(GL_QUADS);
            glVertex2f(boatX+40,395); glVertex2f(boatX+44,395);
            glVertex2f(boatX+44,465); glVertex2f(boatX+40,465);
        glEnd();
        glColor3f(0.92f,0.07f,0.01f);
        glBegin(GL_TRIANGLES);
            glVertex2f(boatX+44,455); glVertex2f(boatX+44,405); glVertex2f(boatX+123,405);
        glEnd();
        glColor3f(0.6f,0.32f,0.06f);
        glBegin(GL_LINES);
            glVertex2f(boatX+44,455); glVertex2f(boatX-4,395);
        glEnd();

        // Ground
        glColor3f(0.35f,0.55f,0.20f); drawRect(0,310,W,54);
        glColor3f(0.70f,0.55f,0.35f); drawRect(0,0,W,315);

        // People (moving)
        glPushMatrix();
        glTranslatef(peopleOffset,0,0);
        // Person 1
        glColor3f(0.2f,0.6f,0.9f); drawRect(62,80,28,50);
        glColor3f(1.0f,0.8f,0.6f); drawCircle(76,140,16);
        glColor3f(0.3f,0.2f,0.1f); glLineWidth(4.0f);
        glBegin(GL_LINES); glVertex2f(70,80); glVertex2f(62,60); glVertex2f(82,80); glVertex2f(90,60); glEnd();
        glColor3f(0.5f,0.3f,0.1f); glBegin(GL_LINES); glVertex2f(90,135); glVertex2f(102,175); glEnd();
        glColor3f(0.9f,0.2f,0.2f); drawCircle(102,193,18);
        // Person 2
        glColor3f(0.9f,0.4f,0.1f); drawRect(412,80,28,50);
        glColor3f(1.0f,0.8f,0.6f); drawCircle(426,140,16);
        glColor3f(0.3f,0.2f,0.1f);
        glBegin(GL_LINES); glVertex2f(420,80); glVertex2f(412,60); glVertex2f(432,80); glVertex2f(440,60); glEnd();
        // Person 3
        glColor3f(0.2f,0.7f,0.3f); drawRect(812,80,28,50);
        glColor3f(1.0f,0.8f,0.6f); drawCircle(826,140,16);
        glBegin(GL_LINES); glVertex2f(820,80); glVertex2f(812,60); glVertex2f(832,80); glVertex2f(840,60); glEnd();
        glColor3f(0.5f,0.3f,0.1f); glBegin(GL_LINES); glVertex2f(840,135); glVertex2f(852,175); glEnd();
        glColor3f(0.2f,0.5f,0.9f); drawCircle(852,193,18);
        // Person 4
        glColor3f(0.8f,0.2f,0.6f); drawRect(672,85,28,50);
        glColor3f(1.0f,0.8f,0.6f); drawCircle(686,145,16);
        glBegin(GL_LINES); glVertex2f(680,85); glVertex2f(672,65); glVertex2f(692,85); glVertex2f(700,65); glEnd();
        // Person 5
        glColor3f(0.1f,0.5f,0.8f); drawRect(520,80,28,50);
        glColor3f(1.0f,0.8f,0.6f); drawCircle(534,140,16);
        glBegin(GL_LINES); glVertex2f(528,80); glVertex2f(520,60); glVertex2f(540,80); glVertex2f(548,60); glEnd();
        // Person 6
        glColor3f(0.9f,0.7f,0.1f); drawRect(920,80,28,50);
        glColor3f(1.0f,0.8f,0.6f); drawCircle(934,140,16);
        glBegin(GL_LINES); glVertex2f(928,80); glVertex2f(920,60); glVertex2f(940,80); glVertex2f(948,60); glEnd();
        glColor3f(0.5f,0.3f,0.1f); glBegin(GL_LINES); glVertex2f(948,135); glVertex2f(958,175); glEnd();
        glColor3f(0.2f,0.8f,0.2f); drawCircle(958,193,18);
        // Person 7
        glColor3f(0.7f,0.2f,0.5f); drawRect(40,95,28,50);
        glColor3f(1.0f,0.8f,0.6f); drawCircle(54,155,16);
        glBegin(GL_LINES); glVertex2f(48,95); glVertex2f(40,75); glVertex2f(60,95); glVertex2f(68,75); glEnd();
        glPopMatrix();

        // Left 1st stall
        glColor3f(0.61f,0.08f,0.02f);
        glBegin(GL_QUADS); glVertex2f(0,200); glVertex2f(50,225); glVertex2f(50,280); glVertex2f(0,265); glEnd();
        glColor3f(0.94f,0.09f,0.02f);
        glBegin(GL_QUADS); glVertex2f(50,225); glVertex2f(265,215); glVertex2f(265,260); glVertex2f(50,280); glEnd();
        glColor3f(1,1,1); drawString(100,239,"KHELNA GHOR");
        glColor3f(0.66f,0.34f,0.12f);
        glBegin(GL_QUADS); glVertex2f(0,140); glVertex2f(200,140); glVertex2f(200,219); glVertex2f(0,200); glEnd();
        glColor3f(0.2f,0.08f,0.0f);
        glBegin(GL_TRIANGLES); glVertex2f(0,200); glVertex2f(50,225); glVertex2f(265,215); glEnd();
        glColor3f(0.98f,0.98f,0.98f);
        glBegin(GL_QUADS); glVertex2f(100,110); glVertex2f(265,110); glVertex2f(200,140); glVertex2f(0,140); glEnd();
        glColor3f(0.78f,0.46f,0.04f);
        glBegin(GL_QUADS); glVertex2f(100,75); glVertex2f(265,75); glVertex2f(265,110); glVertex2f(100,110); glEnd();
        glColor3f(0.19f,0.11f,0.01f);
        glBegin(GL_QUADS); glVertex2f(0,100); glVertex2f(100,75); glVertex2f(100,110); glVertex2f(0,140); glEnd();
        glColor3f(0.42f,0.42f,0.41f);
        glBegin(GL_QUADS); glVertex2f(50,75); glVertex2f(56,75); glVertex2f(56,225); glVertex2f(50,225); glEnd();
        glColor3f(0.67f,0.66f,0.66f);
        glBegin(GL_QUADS); glVertex2f(184,75); glVertex2f(190,75); glVertex2f(190,218); glVertex2f(184,218); glEnd();

        // Center Circus Stall
        glColor3f(1.0f,0.95f,0.0f);
        glBegin(GL_TRIANGLES); glVertex2f(380,280); glVertex2f(510,280); glVertex2f(445,390); glEnd();
        glColor3f(1.0f,0.5f,0.0f);
        glBegin(GL_QUADS); glVertex2f(399,280); glVertex2f(490,280); glVertex2f(490,312); glVertex2f(399,312); glEnd();
        glColor3f(1,1,1); drawString(412,291,"CIRCUS");
        glColor3f(0.06f,0.3f,0.02f);
        glBegin(GL_TRIANGLES); glVertex2f(580,300); glVertex2f(510,280); glVertex2f(445,390); glEnd();
        glColor3f(0.03f,0.12f,0.46f);
        glBegin(GL_TRIANGLES); glVertex2f(380,280); glVertex2f(310,295); glVertex2f(445,390); glEnd();
        glColor3f(1.0f,0.68f,0.0f);
        glBegin(GL_QUADS); glVertex2f(380,170); glVertex2f(510,170); glVertex2f(510,280); glVertex2f(380,280); glEnd();
        glColor3f(1.0f,0.79f,0.38f);
        glBegin(GL_QUADS); glVertex2f(510,170); glVertex2f(580,210); glVertex2f(580,300); glVertex2f(510,280); glEnd();
        glColor3f(0.87f,0.24f,0.01f);
        glBegin(GL_QUADS); glVertex2f(315,180); glVertex2f(374,170); glVertex2f(374,230); glVertex2f(315,218); glEnd();

        // Left 2nd stall
        glColor3f(0.93f,0.24f,0.83f);
        glBegin(GL_QUADS); glVertex2f(265,230); glVertex2f(380,230); glVertex2f(380,280); glVertex2f(265,310); glEnd();
        glColor3f(1,1,1); drawString(271,255,"MISHTI GHOR");
        glColor3f(0.36f,0.02f,0.3f);
        glBegin(GL_TRIANGLES); glVertex2f(265,260); glVertex2f(265,310); glVertex2f(150,270); glEnd();
        glColor3f(0.2f,0.08f,0.0f);
        glBegin(GL_TRIANGLES); glVertex2f(265,211); glVertex2f(380,230); glVertex2f(265,230); glEnd();
        glColor3f(0.51f,0.33f,0.26f);
        glBegin(GL_QUADS); glVertex2f(200,170); glVertex2f(315,170); glVertex2f(315,218); glVertex2f(200,213); glEnd();
        glColor3f(0.98f,0.98f,0.98f);
        glBegin(GL_QUADS); glVertex2f(300,137); glVertex2f(380,137); glVertex2f(315,170); glVertex2f(200,170); glEnd();
        glColor3f(0.78f,0.46f,0.04f);
        glBegin(GL_QUADS); glVertex2f(300,105); glVertex2f(380,105); glVertex2f(380,137); glVertex2f(300,137); glEnd();
        glColor3f(0.19f,0.11f,0.01f);
        glBegin(GL_QUADS); glVertex2f(200,140); glVertex2f(300,105); glVertex2f(300,137); glVertex2f(200,170); glEnd();
        glColor3f(0.67f,0.66f,0.66f);
        glBegin(GL_QUADS); glVertex2f(374,105); glVertex2f(380,105); glVertex2f(380,280); glVertex2f(374,282); glEnd();

        // Rope with festival flags
        glColor3f(0.6f,0.32f,0.06f);
        glBegin(GL_LINES); glVertex2f(265,260); glVertex2f(794,250); glEnd();
        glLineWidth(2.0f);
        glBegin(GL_LINES); glVertex2f(265,260); glVertex2f(794,250); glEnd();
        glColor3f(0.9f,0.2f,0.2f);
        glBegin(GL_TRIANGLES); glVertex2f(300,258); glVertex2f(320,257); glVertex2f(310,243); glEnd();
        glColor3f(1.0f,0.9f,0.1f);
        glBegin(GL_TRIANGLES); glVertex2f(390,255); glVertex2f(415,254); glVertex2f(402,239); glEnd();
        glColor3f(0.2f,0.8f,0.2f);
        glBegin(GL_TRIANGLES); glVertex2f(490,253); glVertex2f(515,252); glVertex2f(502,237); glEnd();
        glColor3f(0.2f,0.5f,0.9f);
        glBegin(GL_TRIANGLES); glVertex2f(600,251); glVertex2f(625,250); glVertex2f(612,235); glEnd();
        glColor3f(0.9f,0.2f,0.2f);
        glBegin(GL_TRIANGLES); glVertex2f(710,250); glVertex2f(735,249); glVertex2f(722,234); glEnd();
        glColor3f(0.9f,0.2f,0.2f);
        glBegin(GL_QUADS); glVertex2f(400,218); glVertex2f(570,218); glVertex2f(570,253); glVertex2f(400,253); glEnd();
        glColor3f(1,1,1); drawString(445,225,"Village Fair");

        // Rightmost stall
        glColor3f(0.98f,0.64f,0.01f);
        glBegin(GL_TRIANGLES); glVertex2f(1000,200); glVertex2f(1000,350); glVertex2f(830,200); glEnd();
        glColor3f(0.82f,0.17f,0.03f);
        glBegin(GL_TRIANGLES); glVertex2f(1000,300); glVertex2f(1000,250); glVertex2f(945,250); glEnd();
        glBegin(GL_TRIANGLES); glVertex2f(995,345); glVertex2f(800,250); glVertex2f(890,250); glEnd();
        glColor3f(0.94f,0.46f,0.07f);
        glBegin(GL_QUADS); glVertex2f(800,200); glVertex2f(1000,200); glVertex2f(1000,250); glVertex2f(800,250); glEnd();
        glColor3f(1,1,1); drawString(856,221,"PUTUL GHOR");
        glColor3f(0.44f,0.2f,0.0f);
        glBegin(GL_QUADS); glVertex2f(880,130); glVertex2f(1000,130); glVertex2f(1000,200); glVertex2f(880,200); glEnd();
        glColor3f(0.96f,0.94f,0.92f);
        glBegin(GL_QUADS); glVertex2f(800,124); glVertex2f(900,107); glVertex2f(1000,130); glVertex2f(860,140); glEnd();
        glColor3f(0.17f,0.06f,0.02f);
        glBegin(GL_QUADS); glVertex2f(900,65); glVertex2f(1000,80); glVertex2f(1000,130); glVertex2f(900,107); glEnd();
        glColor3f(0.68f,0.43f,0.07f);
        glBegin(GL_QUADS); glVertex2f(800,80); glVertex2f(900,65); glVertex2f(900,107); glVertex2f(800,124); glEnd();
        glColor3f(0.11f,0.06f,0.0f);
        glBegin(GL_QUADS); glVertex2f(794,80); glVertex2f(800,80); glVertex2f(800,250); glVertex2f(794,250); glEnd();
        glBegin(GL_QUADS); glVertex2f(894,65); glVertex2f(900,65); glVertex2f(900,200); glVertex2f(894,200); glEnd();

        // 2nd stall from right (blue)
        glColor3f(0.04f,0.37f,0.58f);
        glBegin(GL_TRIANGLES); glVertex2f(620,250); glVertex2f(710,350); glVertex2f(800,250); glEnd();
        glColor3f(0.01f,0.3f,0.61f);
        glBegin(GL_QUADS); glVertex2f(645,250); glVertex2f(775,250); glVertex2f(775,280); glVertex2f(645,280); glEnd();
        glColor3f(1,1,1); drawString(655,260,"VUTER BARI");
        glColor3f(0.07f,0.49f,0.71f);
        glBegin(GL_TRIANGLES); glVertex2f(710,350); glVertex2f(850,274); glVertex2f(800,250); glEnd();
        glBegin(GL_TRIANGLES); glVertex2f(710,350); glVertex2f(600,275); glVertex2f(620,250); glEnd();
        glColor3f(0.76f,0.35f,0.93f);
        glBegin(GL_QUADS); glVertex2f(695,160); glVertex2f(790,160); glVertex2f(790,250); glVertex2f(695,250); glEnd();
        glColor3f(0.22f,0.01f,0.32f);
        glBegin(GL_TRIANGLES); glVertex2f(800,160); glVertex2f(800,200); glVertex2f(830,200); glEnd();
        glBegin(GL_QUADS); glVertex2f(640,185); glVertex2f(695,160); glVertex2f(695,250); glVertex2f(640,250); glEnd();
        glColor3f(0.11f,0.06f,0.0f);
        glBegin(GL_QUADS); glVertex2f(620,125); glVertex2f(626,125); glVertex2f(626,250); glVertex2f(620,250); glEnd();
        glBegin(GL_QUADS); glVertex2f(745,125); glVertex2f(751,125); glVertex2f(751,250); glVertex2f(745,250); glEnd();

        // 3rd stall from right (red/white)
        glColor3f(0.54f,0.11f,0.0f);
        glBegin(GL_TRIANGLES); glVertex2f(740,332); glVertex2f(850,274); glVertex2f(850,365); glEnd();
        glColor3f(1.0f,1.0f,1.0f);
        glBegin(GL_TRIANGLES); glVertex2f(960,327); glVertex2f(850,274); glVertex2f(850,365); glEnd();
        glColor3f(0.54f,0.11f,0.0f);
        glBegin(GL_TRIANGLES); glVertex2f(920,305); glVertex2f(880,288); glVertex2f(850,365); glEnd();
        glColor3f(1,1,1);
        glBegin(GL_TRIANGLES); glVertex2f(780,313); glVertex2f(820,288); glVertex2f(850,365); glEnd();

        // Rightmost tree
        glColor3f(0.2f,0.06f,0.01f);
        glBegin(GL_QUADS); glVertex2f(960,327); glVertex2f(1000,350); glVertex2f(1000,500); glVertex2f(960,535); glEnd();
        glColor3f(0.79f,0.38f,0.02f);
        glBegin(GL_QUADS); glVertex2f(960,327); glVertex2f(970,339); glVertex2f(970,525); glVertex2f(940,550); glEnd();
        glColor3f(0.2f,0.06f,0.01f);
        glBegin(GL_TRIANGLES); glVertex2f(1000,590); glVertex2f(1000,500); glVertex2f(970,525); glEnd();
        glColor3f(0.79f,0.38f,0.02f);
        glBegin(GL_TRIANGLES); glVertex2f(940,550); glVertex2f(950,490); glVertex2f(870,565); glEnd();
        glBegin(GL_TRIANGLES); glVertex2f(940,550); glVertex2f(940,602); glVertex2f(970,525); glEnd();
        glBegin(GL_TRIANGLES); glVertex2f(960,450); glVertex2f(960,420); glVertex2f(900,500); glEnd();
        glBegin(GL_TRIANGLES); glVertex2f(950,450); glVertex2f(940,470); glVertex2f(800,420); glEnd();

        // Leaves (green circles)
        glColor3f(0.01f,0.29f,0.02f);
        drawCircle(870,565,45); drawCircle(940,602,58); drawCircle(960,420,40);
        drawCircle(800,420,40); drawCircle(885,490,27);
        drawCircle(820,570,40); drawCircle(970,590,47); drawCircle(920,430,36);
        drawCircle(760,425,38); drawCircle(915,504,27);

        // Balloons
        glColor3f(1.0f,0.67f,0.06f);
        drawCircle(0,300,25); drawCircle(60,302,25); drawCircle(130,300,22);
        drawCircle(278,330,20); drawCircle(350,310,20);
        glColor3f(1,1,1);
        drawCircle(40,300,25); drawCircle(155,289,23); drawCircle(250,324,20); drawCircle(375,304,20);
        glColor3f(0.0f,0.22f,0.49f);
        drawCircle(80,300,27); drawCircle(182,289,23);
        glColor3f(0.84f,0.0f,0.0f);
        drawCircle(220,318,24); drawCircle(314,320,24);

        // Ferris wheel
        float cx = 110, cy = 430, R = 85.0f;
        glColor3f(0.35f,0.25f,0.15f); glLineWidth(5.0f);
        glBegin(GL_LINES); glVertex2f(cx-90,cy-R-15); glVertex2f(cx,cy); glVertex2f(cx+90,cy-R-15); glVertex2f(cx,cy); glEnd();
        glColor3f(0.45f,0.55f,0.75f); glLineWidth(4.0f);
        glBegin(GL_LINE_STRIP);
            for (int i=0;i<=50;i++) { float a=2.0f*3.14159f*i/50; glVertex2f(cx+R*cosf(a), cy+R*sinf(a)); }
        glEnd();
        glPushMatrix();
            glTranslatef(cx,cy,0); glRotatef(wheelAngle,0,0,1);
            glColor3f(0.55f,0.65f,0.85f); glLineWidth(2.5f);
            glBegin(GL_LINES);
                for (int i=0;i<16;i++) { float a=2.0f*3.14159f*i/16; glVertex2f(0,0); glVertex2f(R*cosf(a), R*sinf(a)); }
            glEnd();
            float colors[8][3]={{0.9f,0.2f,0.2f},{0.2f,0.6f,0.9f},{0.2f,0.8f,0.3f},{0.95f,0.75f,0.1f},
                                {0.85f,0.35f,0.1f},{0.7f,0.2f,0.8f},{0.1f,0.75f,0.75f},{0.9f,0.45f,0.6f}};
            for (int i=0;i<8;i++) {
                float a=2.0f*3.14159f*i/8, gx=R*cosf(a), gy=R*sinf(a);
                glPushMatrix(); glTranslatef(gx,gy,0); glRotatef(-wheelAngle,0,0,1);
                glColor3f(colors[i][0],colors[i][1],colors[i][2]); drawRect(-12,-20,24,14);
                glColor3f(0.8f,0.9f,1.0f); drawRect(-6,-15,12,6);
                glPopMatrix();
            }
        glPopMatrix();
        glColor3f(0.3f,0.3f,0.3f); drawCircle(cx,cy,12);
        glColor3f(0.6f,0.6f,0.6f); drawCircle(cx,cy,6);

        // Push cart
        float cartX=450,cartY=120;
        glPushMatrix(); glTranslatef(cartX,cartY,0);
        glColor3f(0.55f,0.35f,0.15f); drawRect(0,25,100,15); drawRect(5,10,90,15);
        float wx[2]={20,80};
        for (int i=0;i<2;i++) { glColor3f(0.2f,0.15f,0.1f); drawCircle(wx[i],12,15);
                                glColor3f(0.5f,0.3f,0.1f); drawCircle(wx[i],12,5); }
        glColor3f(0.9f,0.2f,0.1f); drawRect(8,40,18,12);
        glColor3f(0.2f,0.7f,0.2f); drawRect(28,40,18,12);
        glColor3f(0.1f,0.4f,0.8f); drawRect(48,40,18,12);
        glColor3f(0.9f,0.8f,0.1f); drawRect(68,40,18,12);
        glColor3f(0.8f,0.3f,0.6f); drawRect(18,54,16,10);
        glColor3f(0.9f,0.5f,0.1f); drawRect(56,54,16,10);
        glColor3f(0.4f,0.4f,0.4f); glLineWidth(4.0f);
        glBegin(GL_LINES); glVertex2f(98,25); glVertex2f(115,40); glVertex2f(115,40); glVertex2f(125,40); glEnd();
        glPopMatrix();
    }

    void update() {
        wheelAngle += 1.2f; if (wheelAngle>=360) wheelAngle-=360;
        boatX -= 1.5f; if (boatX < -150) boatX = W;
        cloud1X -= 0.6f; if (cloud1X < -150) cloud1X = W+100;
        cloud2X -= 0.6f; if (cloud2X < -150) cloud2X = W+100;
        cloud3X -= 0.6f; if (cloud3X < -150) cloud3X = W+100;
        peopleOffset -= 0.6f;
        if (peopleOffset > W) peopleOffset -= W;
        if (peopleOffset < -W) peopleOffset += W;
    }

    void keyPressed(unsigned char key, int x, int y) {
        if (key==27) exit(0);
        if (key=='n') isNight = true;
        if (key=='d') isNight = false;
    }
}





// -----------------------------------------------------------------------------
// 2. MOMI's SCENE – Village with rain/snow, day/night, cow, plane, etc.
//    Original coordinate system: ortho from -65 to 65, -35 to 35
// -----------------------------------------------------------------------------
namespace Momi {
    #ifdef _APPLE_
    #else
    #endif

    // Use double for consistency
    const double eps = 1e-6;
    float birdX = -70.0f;
    float birdWingAngle = 0.0f;
    bool wingUp = true;
    bool keyState[256];
    bool specialKey[256];
    float planeX = -100.0f;
    float planeY = -5.0f;
    bool isRaining = false;
    float rainBlend = 0.0f;
    const int RAIN_COUNT = 400;
    float rainX[RAIN_COUNT];
    float rainY[RAIN_COUNT];
    float rainSpeed[RAIN_COUNT];
    float rainIntensity = 0.0f;
    const float RAIN_STEP = 0.01f;
    const int GROUND_WIDTH = 130;
    float groundSnow[GROUND_WIDTH];
    bool isSnowing = false;
    const int SNOW_COUNT = 200;
    float snowX[SNOW_COUNT];
    float snowY[SNOW_COUNT];
    float snowSpeed[SNOW_COUNT];
    float snowDrift[SNOW_COUNT];
    float snowIntensity = 0.0f;
    const float SNOW_STEP = 0.005f;
    float cowTx = -25;
    int cowDir = 1;
    bool is_day = true;
    float dayNightBlend = 1.0f;
    const float DAY_NIGHT_STEP = 0.01f;
    float sunangle = 0.0f;
    int cnt = 0;
    int down = 0;
    float turbine_angle = 0;
    float turbine_sx = 1.0;
    float turbine_sy = 1.0;
    float cloud1_tx = 0, cloud2_tx = 35, cloud3_tx = -35;
    bool done1, done2, done3;
    float sxcloud = 1, sycloud = 1;
    float tx = 0, ty = 0, angle = 0, sx = 1, sy = 1;

    // Helper functions
    void drawMomiCircle(float x_c, float y_c, float r, float cr, float cg, float cb, float start_deg=0.0f, float end_deg=360.0f) {
        glColor3f(cr, cg, cb);
        glBegin(GL_POLYGON);
            glVertex3f(x_c, y_c, 0.0f);
            for (float i = start_deg; i <= end_deg; i++) {
                float theta = i * (3.14159265f / 180.0f);
                float x = x_c + r * cos(theta);
                float y = y_c + r * sin(theta);
                glVertex3f(x, y, 0.0f);
            }
        glEnd();
    }

    void ddaLine(float x1, float y1, float x2, float y2) {
        float dx = x2 - x1, dy = y2 - y1;
        int steps = (int)ceil(max(fabs(dx), fabs(dy)));
        if(steps == 0) return;
        float xInc = dx / steps, yInc = dy / steps;
        float x = x1, y = y1;
        glBegin(GL_POINTS);
        for(int i = 0; i <= steps; i++){ glVertex2f(x, y); x += xInc; y += yInc; }
        glEnd();
    }

    void filledPolygonWithDDA(vector<pair<float,float>> poly) {
        int n = poly.size();
        for(int i = 0; i < n; i++) ddaLine(poly[i].first, poly[i].second, poly[(i+1)%n].first, poly[(i+1)%n].second);
        float ymin = poly[0].second, ymax = poly[0].second;
        for(auto p : poly){ ymin = min(ymin, p.second); ymax = max(ymax, p.second); }
        for(float y = ymin; y <= ymax; y += 0.1f){
            vector<float> xints;
            for(int i = 0; i < n; i++){
                float x1 = poly[i].first, y1 = poly[i].second, x2 = poly[(i+1)%n].first, y2 = poly[(i+1)%n].second;
                if(fabs(y1 - y2) < 1e-6) continue;
                if(y >= min(y1,y2) && y < max(y1,y2)){
                    float x = x1 + (y - y1)*(x2 - x1)/(y2 - y1);
                    xints.push_back(x);
                }
            }
            sort(xints.begin(), xints.end());
            for(int i = 0; i+1 < xints.size(); i += 2) ddaLine(xints[i], y, xints[i+1], y);
        }
    }

    void drawPixel(float x, float y){ glBegin(GL_POINTS); glVertex2f(x, y); glEnd(); }
    void midpointLine(float x1, float y1, float x2, float y2){
        float dx = x2 - x1, dy = y2 - y1;
        int sx = (dx >= 0) ? 1 : -1, sy = (dy >= 0) ? 1 : -1;
        dx = fabs(dx); dy = fabs(dy);
        float x = x1, y = y1;
        if(dx >= dy){
            float d = 2*dy - dx, incrE = 2*dy, incrNE = 2*(dy - dx);
            for(int i = 0; i <= dx; i++){
                drawPixel(x, y);
                if(d <= 0) d += incrE;
                else { d += incrNE; y += sy; }
                x += sx;
            }
        } else {
            float d = 2*dx - dy, incrE = 2*dx, incrNE = 2*(dx - dy);
            for(int i = 0; i <= dy; i++){
                drawPixel(x, y);
                if(d <= 0) d += incrE;
                else { d += incrNE; x += sx; }
                y += sy;
            }
        }
    }

    void filledPolygonWithDDAMidpoint(const vector<pair<float,float>>& poly){
        int n = poly.size();
        for(int i = 0; i < n; i++) midpointLine(poly[i].first, poly[i].second, poly[(i+1)%n].first, poly[(i+1)%n].second);
        float ymin = poly[0].second, ymax = poly[0].second;
        for(auto &p : poly){ ymin = min(ymin, p.second); ymax = max(ymax, p.second); }
        for(float y = ymin; y <= ymax; y += 0.1f){
            vector<float> xints;
            for(int i = 0; i < n; i++){
                float x1 = poly[i].first, y1 = poly[i].second, x2 = poly[(i+1)%n].first, y2 = poly[(i+1)%n].second;
                if(fabs(y1 - y2) < 1e-6) continue;
                if(y >= min(y1,y2) && y < max(y1,y2)){
                    float x = x1 + (y - y1)*(x2 - x1)/(y2 - y1);
                    xints.push_back(x);
                }
            }
            sort(xints.begin(), xints.end());
            for(int i = 0; i+1 < xints.size(); i += 2) midpointLine(xints[i], y, xints[i+1], y);
        }
    }

    void drawAeroplane() {
        glColor3f(0.9f, 0.9f, 0.9f);
        glBegin(GL_QUADS);
            glVertex3f(-1.5f, -0.2f, -0.2f); glVertex3f( 1.5f, -0.2f, -0.2f);
            glVertex3f( 1.5f,  0.2f, -0.2f); glVertex3f(-1.5f,  0.2f, -0.2f);
            glVertex3f(-1.5f, -0.2f,  0.2f); glVertex3f( 1.5f, -0.2f,  0.2f);
            glVertex3f( 1.5f,  0.2f,  0.2f); glVertex3f(-1.5f,  0.2f,  0.2f);
        glEnd();
        glColor3f(1.0f, 0.3f, 0.3f);
        glBegin(GL_TRIANGLES);
            glVertex3f(1.5f, -0.2f, -0.2f); glVertex3f(1.5f,  0.2f,  0.2f); glVertex3f(2.2f,  0.0f,  0.0f);
        glEnd();
        glColor3f(0.2f, 0.2f, 1.0f);
        glBegin(GL_TRIANGLES);
            glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(-0.5f, 0.0f,  3.0f); glVertex3f( 0.5f, 0.0f,  3.0f);
            glVertex3f(0.0f, 0.0f, 0.0f); glVertex3f(-0.5f, 0.0f, -3.0f); glVertex3f( 0.5f, 0.0f, -3.0f);
        glEnd();
        glColor3f(1.0f, 0.0f, 0.0f);
        glBegin(GL_TRIANGLES);
            glVertex3f(-1.5f, 0.0f, 0.0f); glVertex3f(-2.2f, 1.2f, 0.0f); glVertex3f(-1.0f, 0.0f, 0.0f);
        glEnd();
    }

    void drawBezier(float x0, float y0, float x1, float y1, float x2, float y2, float r, float g, float b) {
        glBegin(GL_POLYGON);
        glColor3f(r,g,b);
        for(float t = 0.0; t <= 1.0; t += 0.0001) {
            float x = (1-t)*(1-t)*x0 + 2*t*(1-t)*x1 + t*t*x2;
            float y = (1-t)*(1-t)*y0 + 2*t*(1-t)*y1 + t*t*y2;
            glVertex3f(x, y, 0.0f);
        }
        glEnd();
    }

    void drawMomiCirclePlain(float cx, float cy, float r) {
        glBegin(GL_POLYGON);
        for (int i = 0; i < 360; i++) {
            float theta = i * 3.14159265f / 180.0f;
            glVertex3f(cx + r * cos(theta), cy + r * sin(theta), 0.0f);
        }
        glEnd();
    }

    void drawTurbine(float x, float y) {
        glLoadIdentity();
        glTranslatef(0,0,0); glScalef(1,1,1); glRotatef(0,0,0,1);
        glColor3f(0.6,0.6,0.6);
        vector<pair<float, float>> polygonPoints = { {x, y},{x + 2, y},{x + 1, y + 20},{x, y + 20} };
        filledPolygonWithDDA(polygonPoints);
        glLoadIdentity();
        glTranslatef(x + 1, y + 20, 0);
        glRotatef(turbine_angle, 0, 0, 1);
        glColor3f(0.9,0.9,0.9);
        for (int i = 1; i <= 3; i++) {
            polygonPoints = { {0, 1},{12, 1},{12, -1}, {0, -1} };
            filledPolygonWithDDA(polygonPoints);
            glRotatef(120, 0, 0, 1);
        }
        glLoadIdentity();
        glTranslatef(0,0,0.0f); glScalef(1,1,1); glRotatef(0,0.0,0.0,1.0);
        drawMomiCircle(x + 1 - 0.35, y + 20, 1.8, 0,0,0,0,360);
    }

    void drawCloud(float x_c, float y_c, float &tx) {
        glLoadIdentity();
        glTranslatef(tx,1,0.0f); glRotatef(0,0.0,0.0,1.0); glScalef(sxcloud,sycloud,1);
        float cloudShade = 1.0f - 0.5f * rainIntensity;
        drawMomiCircle(x_c - 4, y_c, 3, cloudShade, cloudShade, cloudShade, 0, 360);
        drawMomiCircle(x_c - 1, y_c + 1, 4, cloudShade, cloudShade, cloudShade, 0, 360);
        drawMomiCircle(x_c + 3, y_c, 3.5, cloudShade, cloudShade, cloudShade, 0, 360);
        drawMomiCircle(x_c + 1, y_c - 1.5, 3, cloudShade, cloudShade, cloudShade, 0, 360);
        drawMomiCircle(x_c + 2, y_c + 2.5, 2.2, cloudShade, cloudShade, cloudShade, 0, 360);
        drawMomiCircle(x_c - 2, y_c + 2, 2.5, cloudShade, cloudShade, cloudShade, 0, 360);
        drawMomiCircle(x_c + 4, y_c + 1.5, 2, cloudShade, cloudShade, cloudShade, 0, 360);
    }

    void drawSunGlobe(float x, float y, float r) {
        int steps = 100;
        for(int i = 0; i < steps; i++) {
            float t = (float)i / steps;
            float radius = r * (1.0f - t * 0.8f);
            float rainFactor = 1.0f - rainIntensity * 0.6f;
            float nightFactor = dayNightBlend;
            float red   = (0.886f * rainFactor) * nightFactor;
            float green = (0.416f * rainFactor) * nightFactor;
            float blue  = (0.200f * rainFactor) * nightFactor;
            glColor3f(red, green, blue);
            glBegin(GL_TRIANGLE_FAN);
                glVertex3f(x, y, 0.0f);
                for(float angle = 0; angle <= 360; angle += 5) {
                    float theta = angle * 3.14159265f / 180.0f;
                    glVertex3f(x + radius * cos(theta), y + radius * sin(theta), 0.0f);
                }
            glEnd();
        }
    }

    void drawCircleMidpoint(float xc, float yc, float r) {
        int x = 0, y = (int)r, d = 1 - (int)r;
        glBegin(GL_POINTS);
        auto plot8 = [&](int X, int Y){
            glVertex3f(xc + X, yc + Y, 0.0f); glVertex3f(xc - X, yc + Y, 0.0f);
            glVertex3f(xc + X, yc - Y, 0.0f); glVertex3f(xc - X, yc - Y, 0.0f);
            glVertex3f(xc + Y, yc + X, 0.0f); glVertex3f(xc - Y, yc + X, 0.0f);
            glVertex3f(xc + Y, yc - X, 0.0f); glVertex3f(xc - Y, yc - X, 0.0f);
        };
        while (x <= y) {
            for(int i = -x; i <= x; i++) { glVertex3f(xc + i, yc + y, 0.0f); glVertex3f(xc + i, yc - y, 0.0f); }
            for(int i = -y; i <= y; i++) { glVertex3f(xc + i, yc + x, 0.0f); glVertex3f(xc + i, yc - x, 0.0f); }
            if(d < 0) d += 2*x + 3;
            else { d += 2*(x - y) + 5; y--; }
            x++;
        }
        glEnd();
    }

    void drawGhamla(float x, float y) {
        glColor3f(60.0f/255.0f, 35.0f/255.0f, 6.0f/255.0f);
        glBegin(GL_POLYGON);
            float shadowOffsetX = 1.5f, shadowOffsetY = -1.0f;
            glVertex3f(x + shadowOffsetX, y + shadowOffsetY, 0.0f);
            for (float i = 180; i <= 360; i+=1.0f) {
                float theta = i * 3.14159265f / 180.0f;
                float px = x + shadowOffsetX + 6.0f * cosf(theta);
                float py = y + shadowOffsetY + 4.0f * sinf(theta);
                glVertex3f(px, py, 0.0f);
            }
        glEnd();
        glColor3f(141.0f/255.0f, 90.0f/255.0f, 31.0f/255.0f);
        glBegin(GL_POLYGON);
            glVertex3f(x, y, 0.0f);
            for (float i = 180; i <= 360; i+=1.0f) {
                float theta = i * 3.14159265f / 180.0f;
                float px = x + 6.0f * cosf(theta);
                float py = y + 4.0f * sinf(theta);
                glVertex3f(px, py, 0.0f);
            }
        glEnd();
    }

    void drawBoat(float &tx) {
        glLoadIdentity(); glTranslatef(tx,1,0.0f); glRotatef(0,0.0,0.0,1.0); glScalef(1,1,1);
        glColor3f(0.0f,0.0f,0.0f);
        vector<pair<float, float>> polygonPoints = {{75.0f + 0, -17.0f},{35.0f + 0, -17.0f},{45.0f + 0, -24.0f},{65.0f + 0, -24.0f}};
        filledPolygonWithDDA(polygonPoints);
        glColor3f(0.55f, 0.27f, 0.07f);
        polygonPoints = {{50.0f + 0, -17.0f},{50.0f + 0, -2.0f}};
        filledPolygonWithDDA(polygonPoints);
        glColor3f(1.0f,0.0f,0.0f);
        polygonPoints = {{50.0f + 0, -2.0f},{50.0f + 0, -17.0f}, {60.0f + 0, -17.0f}};
        filledPolygonWithDDA(polygonPoints);
    }

    void drawCow(float x, float y, float cowTx) {
        drawMomiCircle(x + cowTx, y+1.0f, 3.5f, 0.55f, 0.27f, 0.07f);
        drawMomiCircle(x + cowDir * 4.0f + cowTx, y+1.5f, 1.5f, 0.55f, 0.27f, 0.07f);
        glColor3f(1.0f,1.0f,1.0f);
        glBegin(GL_TRIANGLES);
            glVertex3f(x +cowDir * 4.5f + cowTx, y+2.5f, 0.0f);
            glVertex3f(x +cowDir * 4.7f + cowTx, y+2.0f, 0.0f);
            glVertex3f(x + cowDir *4.3f + cowTx, y+2.0f, 0.0f);
            glVertex3f(x + cowDir * 3.5f + cowTx, y+2.5f, 0.0f);
            glVertex3f(x +cowDir * 3.7f + cowTx, y+2.0f, 0.0f);
            glVertex3f(x + cowDir *3.3f + cowTx, y+2.0f, 0.0f);
        glEnd();
        glColor3f(0.0f,0.0f,0.0f);
        glBegin(GL_POLYGON);
            glVertex3f(x-2.5f + cowTx, y-1.0f, 0.0f); glVertex3f(x-2.0f + cowTx, y-1.0f, 0.0f);
            glVertex3f(x-2.0f + cowTx, y-2.5f, 0.0f); glVertex3f(x-2.5f + cowTx, y-2.5f, 0.0f);
        glEnd();
        glBegin(GL_POLYGON);
            glVertex3f(x+2.0f + cowTx, y-1.0f, 0.0f); glVertex3f(x+2.5f + cowTx, y-1.0f, 0.0f);
            glVertex3f(x+2.5f + cowTx, y-2.5f, 0.0f); glVertex3f(x+2.0f + cowTx, y-2.5f, 0.0f);
        glEnd();
    }

    void RiverShading() {
        glBegin(GL_QUADS);
        glColor3f(0.2f, 0.4f, 0.8f); glVertex3f(-65.0f, -12.0f, 0.0f); glVertex3f(65.0f, -12.0f, 0.0f);
        glColor3f(0.4f, 0.7f, 1.0f); glVertex3f(65.0f, -24.0f, 0.0f); glVertex3f(-65.0f, -24.0f, 0.0f);
        glEnd();
    }

    void drawTree(float x, float y) {
        float trunkWidth = 1.2f, trunkHeight = 6.0f, baseH = y + trunkHeight;
        glColor3f(0.05f,0.05f,0.05f);
        glBegin(GL_TRIANGLE_FAN);
            glVertex3f(x, y - 0.2f, 0.0f);
            for (float angle = 0; angle <= 360; angle += 5) {
                float rad = angle * 3.14159265f / 180.0f;
                float sx = x + cos(rad) * trunkWidth * 2.0f;
                float sy = y - 0.2f + sin(rad) * 0.5f;
                glVertex3f(sx, sy, 0.0f);
            }
        glEnd();
        glColor3f(0.6f,0.35f,0.1f);
        glBegin(GL_POLYGON);
            glVertex3f(x - trunkWidth/2, y, 0.0f); glVertex3f(x, y, 0.0f);
            glVertex3f(x + trunkWidth/4, y + trunkHeight, 0.0f); glVertex3f(x - trunkWidth/2, y + trunkHeight, 0.0f);
        glEnd();
        glColor3f(0.35f,0.2f,0.05f);
        glBegin(GL_POLYGON);
            glVertex3f(x, y, 0.0f); glVertex3f(x + trunkWidth/2, y, 0.0f);
            glVertex3f(x + trunkWidth/2, y + trunkHeight, 0.0f); glVertex3f(x + trunkWidth/4, y + trunkHeight, 0.0f);
        glEnd();
        int numLeaves = 5;
        float leafR = 2.8f;
        float leafXOffsets[5] = {-2.2f, 2.2f, -1.8f, 1.8f, 0};
        float leafYOffsets[5] = {1.0f, 1.0f, 3.5f, 3.5f, 5.5f};
        for(int i = 0; i < numLeaves; i++){
            float leafX = x + leafXOffsets[i];
            float leafY = baseH + leafYOffsets[i];
            glColor3f(0.1f, 0.7f, 0.2f);
            drawCircleMidpoint(leafX, leafY, leafR);
            glEnd();
        }
    }

    void initRain() {
        for (int i = 0; i < RAIN_COUNT; i++) {
            rainX[i] = -65 + rand() % 130;
            rainY[i] = -35 + rand() % 70;
            rainSpeed[i] = 1.0f + (rand() % 100) / 80.0f;
        }
    }

    void drawRain() {
        int dropsToDraw = int(RAIN_COUNT * rainIntensity);
        glLineWidth(2.0f);
        glColor3f(0.4f, 0.4f, 0.9f);
        glBegin(GL_LINES);
        for (int i = 0; i < dropsToDraw; i++) {
            glVertex3f(rainX[i], rainY[i], 0.0f);
            glVertex3f(rainX[i], rainY[i] - 2.5f, 0.0f);
        }
        glEnd();
        glLineWidth(1.0f);
    }

    void initSnow() {
        for (int i = 0; i < SNOW_COUNT; i++) {
            snowX[i] = -65 + rand() % 130;
            snowY[i] = -35 + rand() % 70;
            snowSpeed[i] = 0.1f + (rand() % 100) / 500.0f;
            snowDrift[i] = ((rand() % 100) - 50) / 500.0f;
        }
        for(int i = 0; i < GROUND_WIDTH; i++) groundSnow[i] = 0.0f;
    }

    void drawSnow() {
        int flakesToDraw = int(SNOW_COUNT * snowIntensity);
        glColor3f(1.0f, 1.0f, 1.0f);
        for (int i = 0; i < flakesToDraw; i++) {
            drawMomiCirclePlain(snowX[i], snowY[i], 0.5f);
        }
    }

    void drawGroundSnow() {
        glColor3f(1.0f, 1.0f, 1.0f);
        for(int i = 0; i < GROUND_WIDTH-1; i++) {
            glBegin(GL_QUADS);
                glVertex2f(i - 65, -35); glVertex2f(i - 64, -35);
                glVertex2f(i - 64, -35 + groundSnow[i+1]); glVertex2f(i - 65, -35 + groundSnow[i]);
            glEnd();
        }
    }

    void drawSingleBird(float x, float y) {
        glLineWidth(2.0f);
        glColor3f(0.1f * dayNightBlend, 0.1f * dayNightBlend, 0.1f * dayNightBlend);
        glBegin(GL_LINE_STRIP);
            glVertex2f(x - 1.5f, y + birdWingAngle);
            glVertex2f(x, y);
            glVertex2f(x + 1.5f, y + birdWingAngle);
        glEnd();
        glLineWidth(1.0f);
    }

    void drawBirds() {
        drawSingleBird(birdX, 20.0f);
        drawSingleBird(birdX - 4.0f, 22.0f);
        drawSingleBird(birdX - 3.0f, 18.0f);
    }

    void drawFilledPolygon(const vector<pair<float, float>>& points) {
        glBegin(GL_POLYGON);
        for (auto &p : points) glVertex3f(p.first, p.second, 0.0f);
        glEnd();
    }

    void Home() {
        vector<pair<float, float>> polygonPoints;
        // Hut body
        glColor3f(223.0f/255.0f, 184.0f/255.0f, 129.0f/255.0f);
        polygonPoints = {{50.0f, -10.0f},{39.0f, -10.0f},{39.0f, -5.0f},{50.0f, -5.0f}};
        filledPolygonWithDDA(polygonPoints);
        polygonPoints = {{50.0f, -10.0f},{50.0f, -5.0f},{51.0f, -5.0f},{55.0f, -1.0f},{58.0f, -5.0f},{58.0f, -10.0f}};
        filledPolygonWithDDA(polygonPoints);
        glColor3f(164.0f/255.0f, 86.0f/255.0f, 38.0f/255.0f);
        polygonPoints = {{38.0f, -5.0f},{43.0f, 0.0f},{56.0f, 0.0f},{51.0f, -5.0f}};
        filledPolygonWithDDA(polygonPoints);
        polygonPoints = {{56.0f, 0.0f},{60.0f, -5.0f},{58.0f, -5.0f},{55.0f, -1.0f}};
        filledPolygonWithDDA(polygonPoints);
        polygonPoints = {{44.0f, -10.0f},{44.0f, -7.0f},{47.0f, -7.0f},{47.0f, -10.0f}};
        filledPolygonWithDDA(polygonPoints);
        polygonPoints = {{54.0f, -7.0f},{54.0f, -5.0f},{56.0f, -5.0f},{56.0f, -7.0f}};
        filledPolygonWithDDA(polygonPoints);
        glColor3f(213.0f/255.0f, 111.0f/255.0f, 22.0f/255.0f);
        polygonPoints = {{-15.0f, -5.0f},{0.0f, -5.0f},{-7.5f, 1.5f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(223.0f/255.0f, 184.0f/255.0f, 129.0f/255.0f);
        polygonPoints = {{-14.0f, -10.0f},{-14.0f, -5.0f},{-1.0f, -5.0f},{-1.0f, -10.0f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(164.0f/255.0f, 86.0f/255.0f, 38.0f/255.0f);
        polygonPoints = {{-3.5f, -6.0f},{-3.5f, -7.5f},{-5.0f, -7.5f},{-5.0f, -6.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{-10.5f, -6.0f},{-10.5f, -7.5f},{-12.0f, -7.5f},{-12.0f, -6.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{-6.0f, -10.0f},{-6.0f, -7.0f},{-9.5f, -7.0f},{-9.5f, -10.0f}};
        drawFilledPolygon(polygonPoints);
        // Right side hut
        glColor3f(223.0f/255.0f, 184.0f/255.0f, 129.0f/255.0f);
        polygonPoints = {{-43.0f, -10.0f},{-32.0f, -10.0f},{-32.0f, -5.0f},{-43.0f, -5.0f}};
        filledPolygonWithDDAMidpoint(polygonPoints);
        polygonPoints = {{-43.0f, -10.0f},{-43.0f, -5.0f},{-44.0f, -5.0f},{-48.0f, -1.0f},{-51.0f, -5.0f},{-51.0f, -10.0f}};
        filledPolygonWithDDAMidpoint(polygonPoints);
        glColor3f(164.0f/255.0f, 86.0f/255.0f, 38.0f/255.0f);
        polygonPoints = {{-31.0f, -5.0f},{-36.0f, 0.0f},{-49.0f, 0.0f},{-44.0f, -5.0f}};
        filledPolygonWithDDA(polygonPoints);
        polygonPoints = {{-49.0f, 0.0f},{-53.0f, -5.0f},{-51.0f, -5.0f},{-48.0f, -1.0f}};
        filledPolygonWithDDA(polygonPoints);
        polygonPoints = {{-37.0f, -10.0f},{-37.0f, -7.0f},{-40.0f, -7.0f},{-40.0f, -10.0f}};
        filledPolygonWithDDAMidpoint(polygonPoints);
        polygonPoints = {{-47.0f, -7.0f},{-47.0f, -5.0f},{-49.0f, -5.0f},{-49.0f, -7.0f}};
        filledPolygonWithDDAMidpoint(polygonPoints);
        glColor3f(122.0f/255.0f, 0.0f, 3.0f/255.0f);
        polygonPoints = {{10.0f, -10.0f},{10.0f, 0.0f},{30.0f, 0.0f},{30.0f, -10.0f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(241.0f/255.0f, 162.0f/255.0f, 95.0f/255.0f);
        polygonPoints = {{12.0f, -10.0f},{12.0f, -2.0f},{16.0f, -2.0f},{16.0f, -10.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{18.0f, -10.0f},{18.0f, -2.0f},{22.0f, -2.0f},{22.0f, -10.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{24.0f, -10.0f},{24.0f, -2.0f},{28.0f, -2.0f},{28.0f, -10.0f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(142.0f/255.0f, 68.0f/255.0f, 19.0f/255.0f);
        polygonPoints = {{8.0f, 0.0f},{10.0f, 2.0f},{30.0f, 2.0f},{32.0f, 0.0f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(122.0f/255.0f, 0.0f, 3.0f/255.0f);
        polygonPoints = {{14.0f, 2.0f},{14.0f, 7.0f},{26.0f, 7.0f},{26.0f, 2.0f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(142.0f/255.0f, 68.0f/255.0f, 19.0f/255.0f);
        polygonPoints = {{12.0f, 7.0f},{14.0f, 9.0f},{26.0f, 9.0f},{28.0f, 7.0f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(180.0f/255.0f, 245.0f/255.0f, 214.0f/255.0f);
        polygonPoints = {{12.5f, -7.0f},{12.5f, -4.0f},{15.5f, -4.0f},{15.5f, -7.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{24.5f, -7.0f},{24.5f, -4.0f},{27.5f, -4.0f},{27.5f, -7.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{15.0f, 3.0f},{15.0f, 6.0f},{17.5f, 6.0f},{17.5f, 3.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{18.5f, 3.0f},{18.5f, 6.0f},{21.0f, 6.0f},{21.0f, 3.0f}};
        drawFilledPolygon(polygonPoints);
        polygonPoints = {{22.0f, 3.0f},{22.0f, 6.0f},{24.5f, 6.0f},{24.5f, 3.0f}};
        drawFilledPolygon(polygonPoints);
        glColor3f(205.0f/255.0f, 205.0f/255.0f, 207.0f/255.0f);
        polygonPoints = {{18.5f, -10.0f},{18.5f, -5.0f},{21.5f, -5.0f},{21.5f, -10.0f}};
        drawFilledPolygon(polygonPoints);
    }

    void sky() {
        float skyDayR = 1.0f, skyDayG = 0.835f, skyDayB = 0.541f;
        float skyRainR = 0.55f, skyRainG = 0.55f, skyRainB = 0.6f;
        float skyNightR = 0.05f, skyNightG = 0.05f, skyNightB = 0.15f;
        float skySnowR = 0.6f, skySnowG = 0.8f, skySnowB = 1.0f;
        float dayR = skyDayR + rainBlend * (skyRainR - skyDayR);
        float dayG = skyDayG + rainBlend * (skyRainG - skyDayG);
        float dayB = skyDayB + rainBlend * (skyRainB - skyDayB);
        float skyR = dayR * dayNightBlend + skyNightR * (1.0f - dayNightBlend);
        float skyG = dayG * dayNightBlend + skyNightG * (1.0f - dayNightBlend);
        float skyB = dayB * dayNightBlend + skyNightB * (1.0f - dayNightBlend);
        skyR = skyR * (1.0f - snowIntensity) + skySnowR * snowIntensity;
        skyG = skyG * (1.0f - snowIntensity) + skySnowG * snowIntensity;
        skyB = skyB * (1.0f - snowIntensity) + skySnowB * snowIntensity;
        glBegin(GL_QUADS);
            glColor3f(skyR, skyG, skyB);
            glVertex3f(-65,-10,0.0); glVertex3f(-65,35,0);
            glVertex3f(65,35,0); glVertex3f(65,-10,0);
        glEnd();
    }

    void update() {
        turbine_angle += 6; if (turbine_angle >= 360) turbine_angle = 0;
        cloud1_tx -= 0.2; if (cloud1_tx <= -80) cloud1_tx = 80;
        cloud2_tx -= 0.2; if (cloud2_tx <= -80) cloud2_tx = 80;
        cloud3_tx -= 0.2; if (cloud3_tx <= -80) cloud3_tx = 80;
        tx -= 1; if (tx <= -150) tx = 20;
        if (isRaining) {
            for (int i = 0; i < RAIN_COUNT; i++) {
                rainY[i] -= rainSpeed[i];
                if (rainY[i] < -35) { rainY[i] = 35; rainX[i] = -65 + rand() % 130; }
            }
        }
        if (isRaining && rainBlend < 1.0f) rainBlend += 0.01f, sxcloud+=0.002, sycloud+=0.002;
        else if (!isRaining && rainBlend > 0.0f) rainBlend -= 0.01f, sxcloud-=0.002, sycloud-=0.002;
        if (isRaining) rainIntensity = min(1.0f, rainIntensity + RAIN_STEP);
        else rainIntensity = max(0.0f, rainIntensity - RAIN_STEP);
        cowTx += 0.1f * cowDir;
        if (cowTx >= 9) cowDir = -1;
        if (cowTx <= -25) cowDir = 1;
        if (is_day && dayNightBlend < 1.0f) dayNightBlend += DAY_NIGHT_STEP, sunangle+=5;
        else if (!is_day && dayNightBlend > 0.0f) dayNightBlend -= DAY_NIGHT_STEP, sunangle-=5;
        if (isSnowing) {
            for (int i = 0; i < SNOW_COUNT; i++) {
                snowY[i] -= snowSpeed[i];
                snowX[i] += snowDrift[i];
                if (snowX[i] < -65) snowX[i] = 65;
                if (snowX[i] > 65) snowX[i] = -65;
                int xIndex = int(snowX[i] + 65);
                if (snowY[i] <= -35 + groundSnow[xIndex]) {
                    groundSnow[xIndex] += 0.05f;
                    if (groundSnow[xIndex] > 5.0f) groundSnow[xIndex] = 5.0f;
                    snowY[i] = 35; snowX[i] = -65 + rand() % 130;
                }
            }
        }
        if (isSnowing && snowIntensity < 1.0f) snowIntensity += SNOW_STEP;
        else if (!isSnowing && snowIntensity > 0.0f) {
            snowIntensity -= SNOW_STEP;
            for (int i = 0; i < 130; i++) groundSnow[i] = 0.0f;
        }
        birdX += 0.15f; if (birdX > 75.0f) birdX = -75.0f;
        if (wingUp) { birdWingAngle += 0.05f; if (birdWingAngle > 0.8f) wingUp = false; }
        else { birdWingAngle -= 0.05f; if (birdWingAngle < -0.4f) wingUp = true; }
        planeX += 0.1f; planeY += 0.05f;
        if (planeX > 90.0f || planeY > 50.0f) { planeX = -100.0f; planeY = -5.0f; }
    }

    void display() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLoadIdentity();
        // Set orthographic projection for this scene
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-65, 65, -35, 35, -35, 35);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        sky();
        drawBirds();
        if (dayNightBlend > 0.1f) drawSunGlobe(-35, 27, 5);
        drawCloud(0, 18, cloud1_tx);
        drawCloud(0, 21, cloud2_tx);
        drawCloud(0, 23, cloud3_tx);
        glLoadIdentity();
        glTranslatef(0,0,0.0f); glRotatef(0,0.0f,0.0f,1.0f); glScalef(1,1,1.0f);
        glBegin(GL_LINES); glColor3f(1.0,1.0,1.0); glVertex3f(-65.0,-10.0, 0.0f); glVertex3f(65.0,-10.0, 0.0f); glEnd();
        drawBezier(-63.5,-10.0,-50.0,38.0,-33.0,-10.0,0.016,0.365,0.294);
        drawBezier(-65.0,-10.0,-52.5,5.0,-45,-10,0.22,0.60,0.525);
        drawBezier(-45.0,-10.0,-32.5,18.0,-20.0,-10.0,0.23137, 0.44314, 0.14902);
        drawBezier(-20.0,-10.0,-5.0,16.0,6.0,-10.0,0.53725, 0.64314, 0.19216);
        drawBezier(6.0,-10.0,23.5,38.0,35.0,-10.0,0.016,0.365,0.294);
        drawBezier(35.0,-10.0,54.0,38.0,65.0,-10.0,0.23137, 0.44314, 0.14902);
        drawTurbine(-20, -10);
        drawTurbine(35, -10);
        float dayR = 0.1f, dayG = 0.5f, dayB = 0.0f;
        float nightR = 0.05f, nightG = 0.2f, nightB = 0.05f;
        float r = dayR * dayNightBlend + nightR * (1.0f - dayNightBlend);
        float g = dayG * dayNightBlend + nightG * (1.0f - dayNightBlend);
        float b = dayB * dayNightBlend + nightB * (1.0f - dayNightBlend);
        glBegin(GL_POLYGON);
            glColor3f(r,g,b);
            glVertex3f(-65.0f,-12.0f,0.0f); glVertex3f(65.0f,-12.0f,0.0f);
            glVertex3f(65.0f,-10.0f,0.0f); glVertex3f(-65.0f,-10.0f,0.0f);
        glEnd();
        drawTree(-58.0,-10.0); drawTree(-22.5,-10.0); drawTree(3.5,-10.0); drawTree(60.0,-10.0);
        Home();
        glBegin(GL_POLYGON);
          glColor3f(0.2f, 0.5f, 0.9f); glVertex3f(-65.0f, -12.0f, 0.0f); glVertex3f(65.0f, -12.0f, 0.0f);
          glColor3f(0.4f, 0.7f, 1.0f); glVertex3f(65.0f, -26.0f, 0.0f); glVertex3f(-65.0f, -26.0f, 0.0f);
        glEnd();
        float groundTopR = dayNightBlend * 0.1f + (1 - dayNightBlend) * 0.05f;
        float groundTopG = dayNightBlend * 0.5f + (1 - dayNightBlend) * 0.2f;
        float groundTopB = dayNightBlend * 0.0f + (1 - dayNightBlend) * 0.05f;
        float groundBottomR = dayNightBlend * 0.4f + (1 - dayNightBlend) * 0.1f;
        float groundBottomG = dayNightBlend * 0.8f + (1 - dayNightBlend) * 0.3f;
        float groundBottomB = dayNightBlend * 0.0f + (1 - dayNightBlend) * 0.1f;
        glBegin(GL_POLYGON);
            glColor3f(groundTopR, groundTopG, groundTopB); glVertex3f(-65.0f, -26.0f, 0.0f); glVertex3f(65.0f, -26.0f, 0.0f);
            glColor3f(groundBottomR, groundBottomG, groundBottomB); glVertex3f(65.0f, -35.0f, 0.0f); glVertex3f(-65.0f, -35.0f, 0.0f);
        glEnd();
        drawBoat(tx);
        glLoadIdentity(); glTranslatef(0,0,0); glScalef(1,1,1); glRotatef(0,0,0,1);
        drawMomiCircle(-52.0f, -20.0f, 2.0f, 0.0f, 0.0f, 0.0f);
        glColor3f(1.0f,0.8f,0.6f);
        glBegin(GL_POLYGON);
            glVertex3f(-51.5f, -22.0f,0.0f); glVertex3f(-51.1f, -22.8f,0.0f); glVertex3f(-50.7f,-23.6f,0.0f);
            glVertex3f(-50.2f,-24.4f,0.0f); glVertex3f(-50.0f,-25.2f,0.0f); glVertex3f(-50.2f,-26.0f,0.0f);
            glVertex3f(-50.7f,-26.4f,0.0f); glVertex3f(-50.4f,-26.8f,0.0f); glVertex3f(-50.5f,-27.0f,0.0f);
            glVertex3f(-49.7f,-27.0f,0.0f); glVertex3f(-53.1f,-27.0f,0.0f); glVertex3f(-53.5f,-27.0f,0.0f);
            glVertex3f(-53.8f,-27.3f,0.0f); glVertex3f(-54.3f,-27.2f,0.0f); glVertex3f(-54.4f,-27.4f,0.0f);
            glVertex3f(-54.3f,-26.8f,0.0f); glVertex3f(-53.8f,-26.0f,0.0f); glVertex3f(-54.0f,-25.2f,0.0f);
            glVertex3f(-53.8f,-24.4f,0.0f); glVertex3f(-53.3f,-23.6f,0.0f); glVertex3f(-52.9f,-22.8f,0.0f);
            glVertex3f(-52.5f,-22.0f,0.0f);
        glEnd();
        drawMomiCircle(-53.0f, -27.0f, 1.5f, 0.55f, 0.27f, 0.07f, 180.0f, 360.0f);
        drawMomiCircle(-51.0f, -27.0f, 1.5f, 0.55f, 0.27f, 0.07f, 180.0f, 360.0f);
        glLineWidth(3.0f); glColor3f(0.55f,0.27f,0.07f);
        glBegin(GL_LINES); glVertex3f(-51.0f,-23.0f,0.0f); glVertex3f(-45.0f,-20.0f,0.0f); glEnd();
        glLineWidth(1.0f);
        glColor3f(0.0f,0.0f,0.0f);
        glBegin(GL_LINES); glVertex3f(-45.0f,-20.0f,0.0f); glVertex3f(-40.0f,-23.0f,0.0f); glEnd();
        drawGhamla(0.0f, -27.0f);
        drawCow(-20.0f, -30.0f, cowTx);
        glLoadIdentity();
        drawSnow();
        drawGroundSnow();
        glLoadIdentity();
        if (rainIntensity > 0.0f) drawRain();
        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluPerspective(60.0, 1300.0/700.0, 1.0, 500.0);
        glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
        glTranslatef(0.0f,0.0f,-80.0f); glTranslatef(planeX, planeY, 0.0f);
        glRotatef(25.0f,1.0f,0.0f,0.0f); glRotatef(15.0f,0.0f,1.0f,0.0f); glRotatef(10.0f,0.0f,0.0f,1.0f);
        glScalef(4.0f,4.0f,4.0f);
        drawAeroplane();
        glPopMatrix(); glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(GL_MODELVIEW);
        glDisable(GL_DEPTH_TEST);
    }

    void keyPressed(unsigned char key, int x, int y) {
        if (key == 'r' || key == 'R') isRaining = !isRaining;
        if (key == 's' || key == 'S') isSnowing = !isSnowing;
        if (key == 'D' || key == 'd') is_day = true;
        if (key == 'N' || key == 'n') is_day = false;
        if (key == 27) exit(0);
    }

    void init() {
        initRain();
        initSnow();
        glClearColor(1,1,1,1);
    }
}

// -----------------------------------------------------------------------------
// 3. RAYEAN's SCENE – Landscape with automatic day/night cycle
// -----------------------------------------------------------------------------
namespace Rayean {
    float dropOffset = 0.0f;
    float rippleR    = 0.0f;
    float riverFlow  = 0.0f;
    float fishX      = -1.2f;
    float birdX      = -1.0f;
    float cloudX     = 0.0f;
    float timeOfDay  = 0.0f;
    float starAngle  = 0.0f;
    float moonPhase  = 0.0f;

    void drawRayeanCircle(float cx, float cy, float r, int n = 60) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= n; i++) {
            float a = 2.0f * 3.14159f * i / n;
            glVertex2f(cx + r * cos(a), cy + r * sin(a));
        }
        glEnd();
    }

    void drawRayeanRing(float cx, float cy, float r, int n = 60) {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < n; i++) {
            float a = 2.0f * 3.14159f * i / n;
            glVertex2f(cx + r * cos(a), cy + r * sin(a));
        }
        glEnd();
    }

    void getSkyColor(float time, float& r, float& g, float& b) {
        if (time < 0.25f) {
            float t = time / 0.25f;
            r = 0.10f + t * 0.23f; g = 0.23f + t * 0.37f; b = 0.36f + t * 0.44f;
        } else if (time < 0.5f) {
            r = 0.33f; g = 0.60f; b = 0.80f;
        } else if (time < 0.75f) {
            float t = (time - 0.5f) / 0.25f;
            r = 0.33f - t * 0.23f; g = 0.60f - t * 0.37f; b = 0.80f - t * 0.44f;
        } else {
            float t = (time - 0.75f) / 0.25f;
            r = 0.10f + t * 0.05f; g = 0.05f + t * 0.03f; b = 0.15f + t * 0.05f;
        }
    }

    float getAmbientLight() {
        if (timeOfDay < 0.25f) return 0.3f + (timeOfDay / 0.25f) * 0.7f;
        else if (timeOfDay < 0.5f) return 1.0f;
        else if (timeOfDay < 0.75f) return 1.0f - ((timeOfDay - 0.5f) / 0.25f) * 0.7f;
        else return 0.3f - ((timeOfDay - 0.75f) / 0.25f) * 0.2f;
    }

    void drawSky() {
        float r,g,b; getSkyColor(timeOfDay, r, g, b);
        glBegin(GL_QUADS);
            glColor3f(r,g,b); glVertex2f(-1.0f, 1.0f); glVertex2f(1.0f, 1.0f);
            if (timeOfDay < 0.5f || timeOfDay > 0.75f) {
                float r2 = r*0.7f, g2 = g*0.7f, b2 = b*0.9f;
                glColor3f(r2,g2,b2);
            } else glColor3f(r,g,b);
            glVertex2f(1.0f, 0.0f); glVertex2f(-1.0f, 0.0f);
        glEnd();
    }

    void drawStars() {
        if (timeOfDay > 0.7f) {
            float intensity = min(1.0f, (timeOfDay - 0.7f) / 0.3f);
            float stars[26][2] = {
                {-0.8f,0.9f},{-0.6f,0.85f},{-0.4f,0.95f},{-0.2f,0.88f},{0.0f,0.92f},{0.2f,0.87f},{0.4f,0.96f},{0.6f,0.89f},
                {0.8f,0.93f},{-0.9f,0.75f},{-0.7f,0.78f},{-0.5f,0.82f},{-0.3f,0.79f},{-0.1f,0.84f},{0.1f,0.81f},{0.3f,0.86f},
                {0.5f,0.80f},{0.7f,0.83f},{0.9f,0.77f},{-0.85f,0.65f},{-0.55f,0.68f},{-0.25f,0.72f},{0.05f,0.67f},{0.35f,0.71f},
                {0.65f,0.69f},{0.85f,0.73f}
            };
            glPointSize(1.5f);
            glBegin(GL_POINTS);
            for (int i=0;i<26;i++) {
                float twinkle = 0.5f + 0.5f * sin(starAngle + i);
                float starBright = intensity * (0.3f + 0.7f * twinkle);
                glColor3f(starBright, starBright, starBright);
                glVertex2f(stars[i][0], stars[i][1]);
            }
            glEnd();
            glPointSize(1.0f);
        }
    }

    void drawSun() {
        if (timeOfDay < 0.75f) {
            float sunIntensity = 1.0f, sunY = 0.78f, sunX = 0.65f;
            if (timeOfDay < 0.25f) {
                float t = timeOfDay / 0.25f;
                sunY = -0.2f + t * 0.98f; sunIntensity = t;
            } else if (timeOfDay > 0.5f) {
                float t = (timeOfDay - 0.5f) / 0.25f;
                sunY = 0.78f - t * 0.98f; sunIntensity = 1.0f - t;
            }
            glColor3f(1.0f, 0.88f * sunIntensity, 0.2f * sunIntensity);
            drawRayeanCircle(sunX, sunY, 0.10f);
            if (timeOfDay > 0.15f && timeOfDay < 0.6f) {
                glColor3f(1.0f, 0.9f * sunIntensity, 0.3f * sunIntensity);
                glLineWidth(2.0f);
                glBegin(GL_LINES);
                for(int i=0;i<12;i++) {
                    float angle = 2.0f * 3.14159f * i / 12;
                    float dx = cos(angle) * 0.15f, dy = sin(angle) * 0.15f;
                    glVertex2f(sunX + dx*0.8f, sunY + dy*0.8f);
                    glVertex2f(sunX + dx*1.2f, sunY + dy*1.2f);
                }
                glEnd();
                glLineWidth(1.0f);
            }
        }
    }

    void drawMoon() {
        if (timeOfDay > 0.65f) {
            float moonIntensity = min(1.0f, (timeOfDay - 0.65f) / 0.35f);
            float moonX = -0.6f, moonY = 0.7f;
            glColor4f(0.8f,0.8f,1.0f,0.3f*moonIntensity); drawRayeanCircle(moonX, moonY, 0.13f);
            glColor3f(0.9f*moonIntensity,0.9f*moonIntensity,1.0f); drawRayeanCircle(moonX, moonY, 0.10f);
            glColor3f(0.7f,0.7f,0.8f);
            drawRayeanCircle(moonX-0.03f, moonY+0.02f, 0.02f);
            drawRayeanCircle(moonX+0.02f, moonY-0.03f, 0.015f);
            drawRayeanCircle(moonX-0.01f, moonY-0.04f, 0.01f);
        }
    }

    void drawCloud(float x, float y) {
        float intensity = getAmbientLight();
        glColor3f(0.95f * intensity, 0.95f * intensity, 0.98f * intensity);
        drawRayeanCircle(x, y, 0.08f);
        drawRayeanCircle(x+0.07f, y-0.02f, 0.07f);
        drawRayeanCircle(x-0.07f, y-0.02f, 0.07f);
        drawRayeanCircle(x+0.12f, y-0.03f, 0.06f);
        drawRayeanCircle(x-0.12f, y-0.03f, 0.06f);
        drawRayeanCircle(x+0.03f, y+0.03f, 0.07f);
        drawRayeanCircle(x-0.03f, y+0.03f, 0.07f);
    }

    void drawBird(float x, float y) {
        if (timeOfDay > 0.2f && timeOfDay < 0.65f) {
            float intensity = getAmbientLight();
            glColor3f(0.1f*intensity, 0.1f*intensity, 0.1f*intensity);
            glLineWidth(2.0f);
            glBegin(GL_LINE_STRIP);
                glVertex2f(x-0.05f, y); glVertex2f(x, y+0.03f); glVertex2f(x+0.05f, y);
            glEnd();
            glBegin(GL_LINE_STRIP);
                glVertex2f(x-0.03f, y+0.02f); glVertex2f(x, y+0.05f); glVertex2f(x+0.03f, y+0.02f);
            glEnd();
            glLineWidth(1.0f);
        }
    }

    void drawMountains() {
        float intensity = getAmbientLight();
        float mtns[3][5] = {
            {-0.62f,0.62f,0.06f,0.42f,0.53f},
            {0.08f,0.72f,0.06f,0.50f,0.47f},
            {0.72f,0.57f,0.06f,0.38f,0.53f}
        };
        for (int i=0;i<3;i++) {
            glBegin(GL_TRIANGLES);
                glColor3f(mtns[i][4]*0.6f*intensity, 0.60f*0.6f*intensity, 0.67f*0.6f*intensity);
                glVertex2f(mtns[i][0], mtns[i][1]);
                glColor3f(mtns[i][4]*intensity, 0.60f*intensity, 0.67f*intensity);
                glVertex2f(mtns[i][0]-mtns[i][3], mtns[i][2]);
                glVertex2f(mtns[i][0]+mtns[i][3], mtns[i][2]);
            glEnd();
        }
    }

    void drawHill(float cx, float baseY, float rx, float ry, float r, float g, float b) {
        float intensity = getAmbientLight();
        glColor3f(r*intensity, g*intensity, b*intensity);
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(cx, baseY);
            for (int i = 0; i <= 80; i++) {
                float a = 3.14159f * i / 80;
                glVertex2f(cx + rx * cos(a), baseY + ry * sin(a));
            }
        glEnd();
    }

    void drawGround() {
        float intensity = getAmbientLight();
        glBegin(GL_QUADS);
            glColor3f(0.23f*intensity, 0.49f*intensity, 0.27f*intensity);
            glVertex2f(-1.0f,-0.15f); glVertex2f(1.0f,-0.15f);
            glColor3f(0.12f*intensity, 0.30f*intensity, 0.15f*intensity);
            glVertex2f(1.0f,-1.0f); glVertex2f(-1.0f,-1.0f);
        glEnd();
    }

    void drawHouse(float x, float y, float scale) {
        float intensity = getAmbientLight();
        bool windowLit = (timeOfDay > 0.65f || timeOfDay < 0.15f);
        glColor4f(0.0f,0.0f,0.0f,0.2f);
        glBegin(GL_QUADS);
            glVertex2f(x+0.02f, y-0.02f); glVertex2f(x+0.17f, y-0.02f);
            glVertex2f(x+0.17f, y); glVertex2f(x+0.02f, y);
        glEnd();
        glColor3f(0.85f*intensity,0.8f*intensity,0.7f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x, y); glVertex2f(x+0.15f*scale, y);
            glVertex2f(x+0.15f*scale, y+0.12f*scale); glVertex2f(x, y+0.12f*scale);
        glEnd();
        glColor3f(0.7f*intensity,0.2f*intensity,0.2f*intensity);
        glBegin(GL_TRIANGLES);
            glVertex2f(x-0.02f*scale, y+0.12f*scale);
            glVertex2f(x+0.17f*scale, y+0.12f*scale);
            glVertex2f(x+0.075f*scale, y+0.20f*scale);
        glEnd();
        glColor3f(0.6f*intensity,0.3f*intensity,0.1f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x+0.12f, y+0.14f); glVertex2f(x+0.14f, y+0.14f);
            glVertex2f(x+0.14f, y+0.20f); glVertex2f(x+0.12f, y+0.20f);
        glEnd();
        glColor3f(0.3f*intensity,0.15f*intensity,0.05f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x+0.05f*scale, y); glVertex2f(x+0.09f*scale, y);
            glVertex2f(x+0.09f*scale, y+0.07f*scale); glVertex2f(x+0.05f*scale, y+0.07f*scale);
        glEnd();
        glColor3f(0.9f*intensity,0.8f*intensity,0.2f*intensity);
        drawRayeanCircle(x+0.083f, y+0.035f, 0.003f);
        if (windowLit) glColor3f(1.0f,0.9f,0.5f);
        else glColor3f(0.5f*intensity,0.8f*intensity,0.9f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x+0.11f*scale, y+0.04f*scale); glVertex2f(x+0.14f*scale, y+0.04f*scale);
            glVertex2f(x+0.14f*scale, y+0.08f*scale); glVertex2f(x+0.11f*scale, y+0.08f*scale);
        glEnd();
        glColor3f(0.2f*intensity,0.1f*intensity,0.05f*intensity);
        glLineWidth(1.5f);
        glBegin(GL_LINES);
            glVertex2f(x+0.125f, y+0.04f); glVertex2f(x+0.125f, y+0.08f);
            glVertex2f(x+0.11f, y+0.06f); glVertex2f(x+0.14f, y+0.06f);
        glEnd();
    }

    void drawPerson(float x, float y, float scale) {
        float intensity = getAmbientLight();
        glColor3f(0.9f*intensity,0.75f*intensity,0.65f*intensity);
        drawRayeanCircle(x, y+0.11f*scale, 0.015f*scale);
        glColor3f(0.0f,0.0f,0.0f);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
            glVertex2f(x-0.005f, y+0.112f); glVertex2f(x+0.005f, y+0.112f);
        glEnd();
        glColor3f(0.5f*intensity,0.2f*intensity,0.1f*intensity);
        glLineWidth(1.5f);
        glBegin(GL_LINE_STRIP);
            for(int i=0;i<=10;i++) {
                float t = 3.14159f * i / 10;
                glVertex2f(x-0.008f+0.016f*i/10.0f, y+0.105f+0.003f*sin(t));
            }
        glEnd();
        glColor3f(0.2f*intensity,0.3f*intensity,0.8f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x-0.015f*scale, y+0.05f*scale); glVertex2f(x+0.015f*scale, y+0.05f*scale);
            glVertex2f(x+0.015f*scale, y+0.09f*scale); glVertex2f(x-0.015f*scale, y+0.09f*scale);
        glEnd();
        glColor3f(0.9f*intensity,0.75f*intensity,0.65f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x-0.028f, y+0.07f); glVertex2f(x-0.015f, y+0.07f);
            glVertex2f(x-0.015f, y+0.08f); glVertex2f(x-0.028f, y+0.08f);
            glVertex2f(x+0.015f, y+0.07f); glVertex2f(x+0.028f, y+0.07f);
            glVertex2f(x+0.028f, y+0.08f); glVertex2f(x+0.015f, y+0.08f);
        glEnd();
        glColor3f(0.1f*intensity,0.1f*intensity,0.1f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x-0.015f*scale, y); glVertex2f(x-0.005f*scale, y);
            glVertex2f(x-0.005f*scale, y+0.05f*scale); glVertex2f(x-0.015f*scale, y+0.05f*scale);
            glVertex2f(x+0.005f*scale, y); glVertex2f(x+0.015f*scale, y);
            glVertex2f(x+0.015f*scale, y+0.05f*scale); glVertex2f(x+0.005f*scale, y+0.05f*scale);
        glEnd();
        glLineWidth(1.0f);
    }

    void drawCow(float x, float y, float scale) {
        float intensity = getAmbientLight();
        glColor3f(0.95f*intensity,0.95f*intensity,0.95f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x, y+0.03f*scale); glVertex2f(x+0.1f*scale, y+0.03f*scale);
            glVertex2f(x+0.1f*scale, y+0.08f*scale); glVertex2f(x, y+0.08f*scale);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f(x+0.08f*scale, y+0.06f*scale); glVertex2f(x+0.12f*scale, y+0.06f*scale);
            glVertex2f(x+0.12f*scale, y+0.1f*scale); glVertex2f(x+0.08f*scale, y+0.1f*scale);
        glEnd();
        glColor3f(0.1f*intensity,0.1f*intensity,0.1f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x+0.02f*scale, y+0.04f*scale); glVertex2f(x+0.05f*scale, y+0.04f*scale);
            glVertex2f(x+0.05f*scale, y+0.07f*scale); glVertex2f(x+0.02f*scale, y+0.07f*scale);
        glEnd();
        glBegin(GL_QUADS);
            glVertex2f(x+0.01f, y+0.06f); glVertex2f(x+0.03f, y+0.06f);
            glVertex2f(x+0.03f, y+0.075f); glVertex2f(x+0.01f, y+0.075f);
        glEnd();
        glColor3f(0.6f*intensity,0.6f*intensity,0.6f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x+0.01f*scale, y); glVertex2f(x+0.025f*scale, y);
            glVertex2f(x+0.025f*scale, y+0.03f*scale); glVertex2f(x+0.01f*scale, y+0.03f*scale);
            glVertex2f(x+0.07f*scale, y); glVertex2f(x+0.085f*scale, y);
            glVertex2f(x+0.085f*scale, y+0.03f*scale); glVertex2f(x+0.07f*scale, y+0.03f*scale);
        glEnd();
        glColor3f(0.3f*intensity,0.3f*intensity,0.3f*intensity);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            glVertex2f(x, y+0.06f); glVertex2f(x-0.03f, y+0.07f);
        glEnd();
        glColor3f(0.0f,0.0f,0.0f);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
            glVertex2f(x+0.105f, y+0.085f);
        glEnd();
        glLineWidth(1.0f);
    }

    void drawRiver() {
        float intensity = getAmbientLight();
        glBegin(GL_QUADS);
            glColor3f(0.20f*intensity,0.47f*intensity,0.65f*intensity);
            glVertex2f(-1.0f,-0.40f); glVertex2f(1.0f,-0.40f);
            glColor3f(0.13f*intensity,0.33f*intensity,0.50f*intensity);
            glVertex2f(1.0f,-0.60f); glVertex2f(-1.0f,-0.60f);
        glEnd();
        if (timeOfDay > 0.65f) {
            float reflectIntensity = min(1.0f, (timeOfDay - 0.65f) / 0.35f);
            glColor4f(0.8f,0.8f,1.0f,0.2f*reflectIntensity);
            glBegin(GL_QUADS);
                glVertex2f(-0.2f, -0.48f); glVertex2f(0.2f, -0.48f);
                glVertex2f(0.3f, -0.52f); glVertex2f(-0.3f, -0.52f);
            glEnd();
        }
        glColor3f(0.60f*intensity,0.85f*intensity,1.0f*intensity);
        glLineWidth(1.5f);
        float waves[] = {-0.50f, -0.10f, 0.30f};
        for (int j=0;j<3;j++) {
            float wx = waves[j];
            glBegin(GL_LINE_STRIP);
                for (int i=0;i<=40;i++) {
                    float t = i/40.0f, x = -1.0f + t*2.0f;
                    float y = -0.48f + 0.01f * sin((t + riverFlow) * 6.28f * 3.0f + wx);
                    glVertex2f(x, y);
                }
            glEnd();
        }
        glLineWidth(1.0f);
    }

    void drawFish(float cx, float cy) {
        float intensity = getAmbientLight();
        float yOffset = 0.015f * sin(cx * 20.0f); cy += yOffset;
        glColor3f(1.0f*intensity,0.6f*intensity,0.1f*intensity);
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(cx, cy);
            for (int i=0;i<=30;i++) {
                float a = 2.0f*3.14159f*i/30;
                glVertex2f(cx+0.05f*cos(a), cy+0.025f*sin(a));
            }
        glEnd();
        glColor3f(0.8f*intensity,0.3f*intensity,0.0f);
        glBegin(GL_QUADS);
            glVertex2f(cx-0.02f, cy-0.015f); glVertex2f(cx+0.02f, cy-0.015f);
            glVertex2f(cx+0.015f, cy+0.015f); glVertex2f(cx-0.015f, cy+0.015f);
        glEnd();
        glColor3f(0.9f*intensity,0.4f*intensity,0.0f);
        glBegin(GL_TRIANGLES);
            glVertex2f(cx-0.03f, cy); glVertex2f(cx-0.07f, cy+0.025f); glVertex2f(cx-0.07f, cy-0.025f);
        glEnd();
        glColor3f(0.0f,0.0f,0.0f);
        glPointSize(3.0f);
        glBegin(GL_POINTS);
            glVertex2f(cx+0.025f, cy+0.008f);
        glEnd();
    }

    void drawWaterfall() {
        float intensity = getAmbientLight();
        float wx = 0.0f, wTop = 0.20f, wBot = -0.38f;
        glColor3f(0.67f*intensity,0.87f*intensity,1.0f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(wx-0.03f, wTop); glVertex2f(wx+0.03f, wTop);
            glVertex2f(wx+0.03f, wBot); glVertex2f(wx-0.03f, wBot);
        glEnd();
        glColor3f(1.0f*intensity,1.0f*intensity,1.0f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(wx-0.008f, wTop); glVertex2f(wx+0.008f, wTop);
            glVertex2f(wx+0.008f, wBot); glVertex2f(wx-0.008f, wBot);
        glEnd();
        float totalH = wTop - wBot;
        float phases[] = {0.0f,0.17f,0.34f,0.50f,0.67f,0.84f};
        float xOff[]   = {-0.016f,0.0f,0.014f,-0.010f,0.018f,-0.004f};
        for (int i=0;i<6;i++) {
            float phase = fmod(dropOffset + phases[i], 1.0f);
            float dropY = wTop - phase * totalH;
            float alpha = (1.0f - phase*0.5f) * intensity;
            glColor4f(0.85f*intensity,0.95f*intensity,1.0f*intensity, alpha);
            glBegin(GL_QUADS);
                glVertex2f(wx + xOff[i] - 0.008f, dropY);
                glVertex2f(wx + xOff[i] + 0.008f, dropY);
                glVertex2f(wx + xOff[i] + 0.006f, dropY - 0.06f);
                glVertex2f(wx + xOff[i] - 0.006f, dropY - 0.06f);
            glEnd();
        }
        glColor4f(0.67f*intensity,0.87f*intensity,1.0f*intensity,0.80f);
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(wx, wBot);
            for (int i=0;i<=60;i++) {
                float a = 2.0f*3.14159f*i/60;
                glVertex2f(wx + 0.10f*cos(a), wBot + 0.028f*sin(a));
            }
        glEnd();
        glLineWidth(1.5f);
        float rAlpha = (1.0f - rippleR / 0.12f) * intensity;
        glColor4f(0.80f*intensity,0.93f*intensity,1.0f*intensity, rAlpha);
        drawRayeanRing(wx, wBot, rippleR);
        drawRayeanRing(wx, wBot, rippleR*0.55f);
        glLineWidth(1.0f);
    }

    void drawTree(float x, float y, float h) {
        float intensity = getAmbientLight();
        float tw = h * 0.48f;
        glColor3f(0.36f*intensity,0.23f*intensity,0.12f*intensity);
        glBegin(GL_QUADS);
            glVertex2f(x-0.012f, y); glVertex2f(x+0.012f, y);
            glVertex2f(x+0.012f, y-h*0.25f); glVertex2f(x-0.012f, y-h*0.25f);
        glEnd();
        glColor3f(0.10f*intensity,0.40f*intensity,0.13f*intensity);
        glBegin(GL_TRIANGLES);
            glVertex2f(x, y+h); glVertex2f(x-tw, y+h*0.45f); glVertex2f(x+tw, y+h*0.45f);
        glEnd();
        glColor3f(0.08f*intensity,0.34f*intensity,0.10f*intensity);
        glBegin(GL_TRIANGLES);
            glVertex2f(x, y+h*0.72f); glVertex2f(x-tw, y+h*0.22f); glVertex2f(x+tw, y+h*0.22f);
        glEnd();
        glColor3f(0.05f*intensity,0.25f*intensity,0.07f*intensity);
        glBegin(GL_TRIANGLES);
            glVertex2f(x, y+h*0.45f); glVertex2f(x-tw*0.7f, y+h*0.05f); glVertex2f(x+tw*0.7f, y+h*0.05f);
        glEnd();
    }

    void drawFlower(float x, float y) {
        float intensity = getAmbientLight();
        glColor3f(1.0f*intensity,0.4f*intensity,0.6f*intensity);
        drawRayeanCircle(x+0.01f, y+0.01f, 0.008f);
        drawRayeanCircle(x-0.01f, y+0.01f, 0.008f);
        drawRayeanCircle(x+0.01f, y-0.01f, 0.008f);
        drawRayeanCircle(x-0.01f, y-0.01f, 0.008f);
        drawRayeanCircle(x, y, 0.008f);
        glColor3f(1.0f*intensity,0.8f*intensity,0.2f*intensity);
        drawRayeanCircle(x, y, 0.005f);
        glColor3f(0.1f*intensity,0.6f*intensity,0.1f*intensity);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            glVertex2f(x, y-0.012f); glVertex2f(x, y-0.035f);
        glEnd();
    }

    void drawButterfly(float x, float y) {
        float intensity = getAmbientLight();
        glColor3f(0.9f*intensity,0.3f*intensity,0.6f*intensity);
        glBegin(GL_TRIANGLES);
            glVertex2f(x, y); glVertex2f(x-0.025f, y+0.015f); glVertex2f(x-0.02f, y-0.005f);
            glVertex2f(x, y); glVertex2f(x+0.025f, y+0.015f); glVertex2f(x+0.02f, y-0.005f);
            glVertex2f(x, y); glVertex2f(x-0.02f, y-0.015f); glVertex2f(x-0.015f, y+0.005f);
            glVertex2f(x, y); glVertex2f(x+0.02f, y-0.015f); glVertex2f(x+0.015f, y+0.005f);
        glEnd();
        glColor3f(0.2f*intensity,0.1f*intensity,0.1f*intensity);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
            glVertex2f(x, y);
        glEnd();
    }

    void drawFireflies() {
        if (timeOfDay > 0.7f) {
            float intensity = min(1.0f, (timeOfDay - 0.7f) / 0.3f);
            float fireflyPos[9][2] = {
                {-0.7f,-0.2f},{-0.5f,-0.15f},{-0.3f,-0.25f},{0.2f,-0.2f},{0.4f,-0.18f},
                {0.6f,-0.22f},{0.8f,-0.17f},{-0.1f,-0.28f},{0.1f,-0.3f}
            };
            for (int i=0;i<9;i++) {
                float twinkle = 0.3f + 0.7f * sin(starAngle * 3.0f + i);
                glColor4f(1.0f,0.9f,0.2f, twinkle * intensity * 0.8f);
                drawRayeanCircle(fireflyPos[i][0], fireflyPos[i][1], 0.005f);
            }
        }
    }

    void display() {
        glClear(GL_COLOR_BUFFER_BIT);
        drawSky();
        drawStars();
        drawMoon();
        drawCloud(cloudX - 0.5f, 0.75f);
        drawCloud(cloudX + 0.3f, 0.82f);
        drawCloud(cloudX + 0.8f, 0.70f);
        drawBird(birdX, 0.65f);
        drawBird(birdX + 0.15f, 0.70f);
        drawBird(birdX - 0.1f, 0.60f);
        drawSun();
        drawMountains();
        drawHill(-0.52f, -0.05f, 0.58f, 0.42f, 0.23f, 0.49f, 0.27f);
        drawHill( 0.42f,  0.00f, 0.52f, 0.40f, 0.18f, 0.42f, 0.22f);
        drawHill(-0.05f,  0.12f, 0.44f, 0.36f, 0.20f, 0.45f, 0.24f);
        drawGround();
        drawFlower(-0.3f, -0.28f);
        drawFlower(-0.25f, -0.32f);
        drawFlower(0.45f, -0.30f);
        drawFlower(0.5f, -0.34f);
        drawButterfly(-0.15f, 0.15f);
        drawFireflies();
        drawHouse(-0.85f, -0.15f, 1.2f);
        drawHouse(-0.55f, -0.1f, 0.9f);
        drawHouse(0.75f, -0.18f, 1.0f);
        drawPerson(-0.65f, -0.2f, 1.3f);
        drawPerson(-0.40f, -0.25f, 1.2f);
        drawPerson(0.85f, -0.22f, 1.1f);
        drawCow(0.3f, -0.15f, 1.0f);
        drawCow(0.6f, -0.20f, 1.2f);
        drawCow(-0.2f, -0.18f, 0.9f);
        drawRiver();
        drawFish(fishX, -0.45f);
        drawFish(fishX - 0.3f, -0.52f);
        drawFish(fishX - 0.6f, -0.48f);
        drawWaterfall();
        drawTree(-0.75f, -0.35f, 0.26f);
        drawTree(-0.62f, -0.37f, 0.20f);
        drawTree(0.55f, -0.33f, 0.28f);
        drawTree(0.70f, -0.35f, 0.22f);
        drawTree(0.84f, -0.37f, 0.18f);
        drawTree(-0.3f, -0.38f, 0.24f);
    }

    void update() {
        dropOffset += 0.012f; if (dropOffset > 0.65f) dropOffset = 0.0f;
        rippleR += 0.008f; if (rippleR > 0.12f) rippleR = 0.0f;
        riverFlow += 0.005f; if (riverFlow > 1.0f) riverFlow = 0.0f;
        fishX += 0.003f; if (fishX > 1.2f) fishX = -1.2f;
        birdX += 0.008f; if (birdX > 1.3f) birdX = -1.3f;
        cloudX += 0.0015f; if (cloudX > 1.5f) cloudX = -1.5f;
        timeOfDay += 0.0005f; if (timeOfDay > 1.0f) timeOfDay = 0.0f;
        starAngle += 0.05f;
        moonPhase += 0.002f;
    }
}

// ---------------------------- GLOBAL CALLBACKS ----------------------------
int winWidth = 1000, winHeight = 650;

void globalDisplay() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (currentScene == 1) {
        // Trino's scene expects ortho 0..W, 0..H
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluOrtho2D(0, W, 0, H);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        Trino::display();
    } else if (currentScene == 2) {
        // Momi's scene sets its own projection
        Momi::display();
    } else if (currentScene == 3) {
        // Rayean's scene expects ortho -1..1, -1..1
        glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluOrtho2D(-1, 1, -1, 1);
        glMatrixMode(GL_MODELVIEW); glLoadIdentity();
        Rayean::display();
    }
    glutSwapBuffers();
}

void globalTimer(int) {
    if (currentScene == 1) Trino::update();
    else if (currentScene == 2) Momi::update();
    else if (currentScene == 3) Rayean::update();
    glutTimerFunc(16, globalTimer, 0);
    glutPostRedisplay();
}

void globalKeyboard(unsigned char key, int x, int y) {
    if (currentScene == 1) Trino::keyPressed(key, x, y);
    else if (currentScene == 2) Momi::keyPressed(key, x, y);
    // Rayean has no specific key actions defined; we can pass but it's fine.
    if (key == 27) exit(0);
}

void globalSpecial(int key, int x, int y) {
    if (key == GLUT_KEY_RIGHT) {
        currentScene = (currentScene % 3) + 1;  // cycle 1->2->3->1
        // Reinitialize any needed state? For simplicity we keep each scene's internal state.
        // Optionally, reset variables if required. For now it's fine.
        glutPostRedisplay();
    }
}

void globalReshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (currentScene == 1) {
        gluOrtho2D(0, W, 0, H);
    } else if (currentScene == 2) {
        // Momi's scene will set its own ortho in display, but we set a safe default
        gluOrtho2D(-65, 65, -35, 35);
    } else {
        gluOrtho2D(-1, 1, -1, 1);
    }
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(W, H);
    glutCreateWindow("Village Fair - Three Scenes | Press RIGHT ARROW to switch");
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    Momi::init();  // Initialize rain/snow arrays
    glutDisplayFunc(globalDisplay);
    glutReshapeFunc(globalReshape);
    glutKeyboardFunc(globalKeyboard);
    glutSpecialFunc(globalSpecial);
    glutTimerFunc(16, globalTimer, 0);
    glutMainLoop();
    return 0;
}
