#include "glos.h"

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glaux.h>
#include <math.h>
#define PI 3.14159265

void myinit(void);
void CALLBACK display(void);
void CALLBACK myReshape(GLsizei w, GLsizei h);
void CALLBACK MutaSecundarS(void);
void CALLBACK MutaSecundarD(void);
void CALLBACK MutaMinutarS(void);
void CALLBACK MutaMinutarD(void);
void CALLBACK MutaOraS(void);
void CALLBACK MutaOraD(void);
void CALLBACK rot_z_up(void);
void CALLBACK rot_z_down(void);
void CALLBACK MutaToate(void);


static GLfloat x = 0;
static GLfloat y = 0;
static GLfloat z = 0;
static GLfloat alfa = 0;
    

void myinit(void) {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0); 
    glEnable(GL_NORMALIZE);

    GLfloat light_amb[] = { 0.2, 0.2, 0.2, 1.0 };
    GLfloat light_dif[] = { 0.75, 0.75, 0.75, 1.0 };
    GLfloat light_spec[] = { 0.3, 0.3, 0.3, 1.0 };

    glLightfv(GL_LIGHT0, GL_AMBIENT, light_amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_dif);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_spec);


   
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE); 

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
   
}


void CALLBACK MutaSecundarS(void)
{
    x = x + 20.0;
}

void CALLBACK MutaSecundarD(void)
{
    x = x - 20.0;
}

void CALLBACK MutaMinutarS(void)
{
    y = y + 10.0;
}

void CALLBACK MutaMinutarD(void)
{
    y = y - 10.0;
}

void CALLBACK MutaOraS(void)
{
    z = z + 3.0;
}

void CALLBACK MutaOraD(void)
{
    z = z - 3.0;
}

void CALLBACK rot_z_up(void)
{
    alfa = alfa - 15.0;
}

void CALLBACK rot_z_down(void)
{
    alfa = alfa + 15.0;
}

void CALLBACK MutaToate(void)
{
    x = x - 20.0;
    y = y - 10.0;
    z = z - 3.0;
}


void computeShadowMatrix(GLfloat shadowMat[4][4], GLfloat lightPos[4], GLfloat plane[4])
{
    GLfloat dot = plane[0] * lightPos[0] + plane[1] * lightPos[1] + plane[2] * lightPos[2] + plane[3] * lightPos[3];

    shadowMat[0][0] = dot - lightPos[0] * plane[0];
    shadowMat[1][0] = -lightPos[0] * plane[1];
    shadowMat[2][0] = -lightPos[0] * plane[2];
    shadowMat[3][0] = -lightPos[0] * plane[3];

    shadowMat[0][1] = -lightPos[1] * plane[0];
    shadowMat[1][1] = dot - lightPos[1] * plane[1];
    shadowMat[2][1] = -lightPos[1] * plane[2];
    shadowMat[3][1] = -lightPos[1] * plane[3];

    shadowMat[0][2] = -lightPos[2] * plane[0];
    shadowMat[1][2] = -lightPos[2] * plane[1];
    shadowMat[2][2] = dot - lightPos[2] * plane[2];
    shadowMat[3][2] = -lightPos[2] * plane[3];

    shadowMat[0][3] = -lightPos[3] * plane[0];
    shadowMat[1][3] = -lightPos[3] * plane[1];
    shadowMat[2][3] = -lightPos[3] * plane[2];
    shadowMat[3][3] = dot - lightPos[3] * plane[3];

}

void desenezSilueta(GLUquadricObj* q)
{
    glPushMatrix();
    gluCylinder(q, 100, 100, 10, 64, 1);
    glPopMatrix();
}

void desenezCeas(GLUquadricObj* q)
{ 
   
    //CADRAN SPATE
    glColor3f(0.0, 0.0, 0.0);

    glPushMatrix();
    gluDisk(q, 0, 100, 64, 20);
    glPopMatrix();


    //CARCASA
    glColor3f(0.2, 0.2, 0.2);

    glPushMatrix();
    gluCylinder(q, 100, 100, 10, 64, 10);
    glPopMatrix();



    //RAMA CADRAN
    glColor3f(0.0, 0.0, 0.0);

    glPushMatrix();
    glTranslatef(0.0, 0.0, 10.0);
    gluDisk(q, 90, 100, 64, 20);
    glPopMatrix();

    //CADRAN FATA
    glColor3f(1.0, 0.75, 0.8);

    glPushMatrix();
    glTranslatef(0.0, 0.0, 10.0);
    gluDisk(q, 0, 90, 64, 20);
    glPopMatrix();
   

    //IMPARTIRE ORE
    glColor3f(0.0, 0.0, 0.0);

    glBegin(GL_LINES);
    for (int i = 0; i < 12; i++) {
        float unghi = i * 30.0 * (PI / 180.0);

        float x_start = 85 * sin(unghi);
        float y_start = 85 * cos(unghi);

        float x_end = 90 * sin(unghi);
        float y_end = 90 * cos(unghi);

        glVertex3f(x_start, y_start, 10.1);
        glVertex3f(x_end, y_end, 10.1);
    }
    glEnd();

    glLineWidth(2.0);
    for (int i = 1; i <= 12; i++) {
        glPushMatrix();

        float unghiRad = i * 30.0 * (PI / 180.0);

        float xPos = 75.0 * sin(unghiRad);
        float yPos = 75.0 * cos(unghiRad);

        glTranslatef(xPos, yPos, 10.2);

        glBegin(GL_LINES);
        if (i == 1) { // I
            glVertex2f(0, -4); glVertex2f(0, 4);
        }
        else if (i == 2) { // II
            glVertex2f(-2, -4); glVertex2f(-2, 4);
            glVertex2f(2, -4);  glVertex2f(2, 4);
        }
        else if (i == 3) { // III
            glVertex2f(-4, -4); glVertex2f(-4, 4);
            glVertex2f(0, -4);  glVertex2f(0, 4);
            glVertex2f(4, -4);  glVertex2f(4, 4);
        }
        else if (i == 4) { // IV
            glVertex2f(-6, -4); glVertex2f(-6, 4);
            glVertex2f(-3, 4);  glVertex2f(0, -4);
            glVertex2f(0, -4);  glVertex2f(3, 4);
        }
        else if (i == 5) { // V
            glVertex2f(-3, 4);  glVertex2f(0, -4);
            glVertex2f(0, -4);  glVertex2f(3, 4);
        }
        else if (i == 6) { // VI
            glVertex2f(-3, 4);  glVertex2f(0, -4);
            glVertex2f(0, -4);  glVertex2f(3, 4);
            glVertex2f(6, -4);  glVertex2f(6, 4);
        }
        else if (i == 7) { // VII
            glVertex2f(-3, 4);  glVertex2f(0, -4);
            glVertex2f(0, -4);  glVertex2f(3, 4);
            glVertex2f(6, -4);  glVertex2f(6, 4);
            glVertex2f(10, -4);  glVertex2f(10, 4);
        }
        else if (i == 8) { // VIII
            glVertex2f(-3, 4);  glVertex2f(0, -4);
            glVertex2f(0, -4);  glVertex2f(3, 4);
            glVertex2f(6, -4);  glVertex2f(6, 4);
            glVertex2f(10, -4);  glVertex2f(10, 4);
            glVertex2f(14, -4);  glVertex2f(14, 4);
        }
        else if (i == 9) { // IX
            glVertex2f(-6, -4); glVertex2f(-6, 4);
            glVertex2f(-3, -4); glVertex2f(3, 4);
            glVertex2f(-3, 4);  glVertex2f(3, -4);
        }
        else if (i == 10) { // X
            glVertex2f(-3, -4); glVertex2f(3, 4);
            glVertex2f(-3, 4);  glVertex2f(3, -4);
        }
        else if (i == 11) { // XI
            glVertex2f(-3, -4); glVertex2f(3, 4);
            glVertex2f(-3, 4);  glVertex2f(3, -4);
            glVertex2f(6, -4);  glVertex2f(6, 4);
        }
        else if (i == 12) { // XII
            glVertex2f(-3, -4); glVertex2f(3, 4);
            glVertex2f(-3, 4);  glVertex2f(3, -4);
            glVertex2f(6, -4);  glVertex2f(6, 4);
            glVertex2f(10, -4);  glVertex2f(10, 4);
        }
        glEnd();
        glPopMatrix();
    }

    //MIJLOC CEAS 
    glColor3f(0.0, 0.0, 0.0);

    glPushMatrix();
    glTranslatef(0.0, 0.0, 10.1);
    gluDisk(q, 0, 4, 64, 20);
    glPopMatrix();


    //LINIE SECUNDAR 
    glPushMatrix();
    glColor3f(1.0, 0.0, 0.0);
    glTranslatef(0.0, 0.0, 10.1);
    glRotatef(x, 0, 0, 1);
    glLineWidth(1.5);
    glBegin(GL_LINES);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.0, 60.0);
    glEnd();
    glPopMatrix();

    //LINIE MINUTAR
    glPushMatrix();
    glColor3f(0.0, 0.0, 0.0);
    glTranslatef(0.0, 0.0, 10.1);
    glRotatef(y, 0, 0, 1);
    glLineWidth(4.5);
    glBegin(GL_LINES);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.0, 50.0);
    glEnd();
    glPopMatrix();


    //LINIE ORA
    glPushMatrix();
    glColor3f(0.0, 0.0, 0.0);
    glTranslatef(0.0, 0.0, 10.1);
    glRotatef(z, 0, 0, 1);
    glLineWidth(4.5);
    glBegin(GL_LINES);
    glVertex2f(0.0, 0.0);
    glVertex2f(0.0, 33.0);
    glEnd();
    glPopMatrix();


    //GEAM
    glColor4f(1.0, 1.0, 1.0, 0.3);
    glPushMatrix();
    glTranslatef(0.0, 0.0, 10.5);
    gluDisk(q, 0, 95, 64, 1);
    glPopMatrix();
   
}


void CALLBACK display(void)
{

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();
    
    GLUquadricObj* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluQuadricDrawStyle(q, GLU_FILL);

    GLfloat lightPos[] = { 50.0, 50.0, 100.0, 1.0 };  
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

    glRotatef(alfa, 1, 0, 0);

   

    //PERETE

    glEnable(GL_LIGHTING);

    glColor3f(0.6, 0.7, 0.9);

    glBegin(GL_QUADS);

    // fata din fata 
    glNormal3f(0.0, 0.0, 1.0);

    glVertex3f(-400.0, -400.0, 0.0);
    glVertex3f(400.0, -400.0, 0.0);
    glVertex3f(400.0, 400.0, 0.0);
    glVertex3f(-400.0, 400.0, 0.0);

    // fata din spate
    glNormal3f(0.0, 0.0, -1.0);

    glVertex3f(-400.0, -400.0, -50.0);
    glVertex3f(400.0, -400.0, -50.0);
    glVertex3f(400.0, 400.0, -50.0);
    glVertex3f(-400.0, 400.0, -50.0);

    // sus
    glNormal3f(0.0, 1.0, 0.0);

    glVertex3f(-400.0, 400.0, 0.0);
    glVertex3f(400.0, 400.0, 0.0);
    glVertex3f(400.0, 400.0, -50.0);
    glVertex3f(-400.0, 400.0, -50.0);

    // jos
    glNormal3f(0.0, -1.0, 0.0);

    glVertex3f(-400.0, -400.0, 0.0);
    glVertex3f(400.0, -400.0, 0.0);
    glVertex3f(400.0, -400.0, -50.0);
    glVertex3f(-400.0, -400.0, -50.0);

    // stanga
    glNormal3f(-1.0, 0.0, 0.0);

    glVertex3f(-400.0, -400.0, 0.0);
    glVertex3f(-400.0, 400.0, 0.0);
    glVertex3f(-400.0, 400.0, -50.0);
    glVertex3f(-400.0, -400.0, -50.0);

    // dreapta
    glNormal3f(1.0, 0.0, 0.0);

    glVertex3f(400.0, -400.0, 0.0);
    glVertex3f(400.0, 400.0, 0.0);
    glVertex3f(400.0, 400.0, -50.0);
    glVertex3f(400.0, -400.0, -50.0);

    glEnd();
   
   

    //UMBRA

    if (cos(alfa * PI / 180.0) > 0.0) {

        float rad = alfa * PI / 180.0;

        GLfloat localLightPos[] = {lightPos[0], lightPos[1] * cos(rad) + lightPos[2] * sin(rad), -lightPos[1] * sin(rad) + lightPos[2] * cos(rad), 1.0};

        GLfloat planPerete[] = { 0.0, 0.0, 1.0, 0.0 };
        GLfloat shadowMat[4][4];

        computeShadowMatrix(shadowMat, localLightPos, planPerete);

        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glColor4f(0.0, 0.0, 0.0, 0.2);

        glPushMatrix();
        glMultMatrixf((GLfloat*)shadowMat);
        desenezSilueta(q);
        glPopMatrix();

        glEnable(GL_DEPTH_TEST);
        glEnable(GL_LIGHTING);
    }

    desenezCeas(q);      

    gluDeleteQuadric(q);
    glFlush();
}


void CALLBACK myReshape(GLsizei w, GLsizei h)
{
    if (!h) return;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (w <= h)
        glOrtho(-160.0, 160.0, -160.0 * (GLfloat)h / (GLfloat)w,
            160.0 * (GLfloat)h / (GLfloat)w, -500.0, 500.0);
    else
        glOrtho(-160.0 * (GLfloat)w / (GLfloat)h,
            160.0 * (GLfloat)w / (GLfloat)h, -160.0, 160.0, -500.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv)
{
    auxInitDisplayMode(AUX_SINGLE | AUX_RGB | AUX_DEPTH);
    auxInitPosition(0, 0, 400, 400);
    auxInitWindow("CEAS DE PERETE");
    myinit();
    auxKeyFunc(AUX_LEFT, MutaSecundarS);
    auxKeyFunc(AUX_RIGHT, MutaSecundarD);
    auxKeyFunc(AUX_UP, MutaMinutarS);
    auxKeyFunc(AUX_DOWN, MutaMinutarD);
    auxKeyFunc(AUX_a, MutaOraS);
    auxKeyFunc(AUX_d, MutaOraD);
    auxKeyFunc(AUX_w, MutaToate);
    auxMouseFunc(AUX_LEFTBUTTON, AUX_MOUSEDOWN, rot_z_up);
    auxMouseFunc(AUX_RIGHTBUTTON, AUX_MOUSEDOWN, rot_z_down);


    auxReshapeFunc(myReshape);
    auxMainLoop(display);

    return(0);
}
