//=====================
// PINES
//=====================

// Luces
int laterales[2] = {18, 19};
int centrales[2] = {21, 22};

// Botones
int BTN_CAMBIO = 4;
int BTN_APAGADO = 5;

// Display (a,b,c,d,e,f,g)
int display[7] = {13, 12, 14, 27, 26, 25, 33};

//=====================
// MATRIZ DISPLAY
// A - L - C - F
//=====================

const bool letras[4][7] = {
 //a b c d e f g
 {1,1,1,0,1,1,1}, // A
 {0,0,0,1,1,1,0}, // L
 {1,0,0,1,1,1,0}, // C
 {1,0,0,0,1,1,1}  // F
};

//=====================

volatile bool cambio = false;
volatile bool apagado = false;

int estado = 0;

unsigned long tiempo = 0;
bool parpadeo = true;

//=====================
// INTERRUPCIONES
//=====================

void IRAM_ATTR isrCambio()
{
    cambio = true;
}

void IRAM_ATTR isrApagado()
{
    apagado = true;
}

//=====================
// DISPLAY
//=====================

void mostrar(int letra)
{
    for(int i=0;i<7;i++)
    {
        digitalWrite(display[i], letras[letra][i]);
    }
}

void apagarDisplay()
{
    for(int i=0;i<7;i++)
    {
        digitalWrite(display[i], LOW);
    }
}

//=====================
// LUCES
//=====================

void actualizarLuces()
{
    switch(estado)
    {

    case 0: // Apagado

        for(int i=0;i<2;i++)
        {
            digitalWrite(laterales[i],LOW);
            digitalWrite(centrales[i],LOW);
        }

    break;

    case 1: // Todo

        for(int i=0;i<2;i++)
        {
            digitalWrite(laterales[i],HIGH);
            digitalWrite(centrales[i],HIGH);
        }

        mostrar(3); //F

    break;

    case 2: //Laterales

        for(int i=0;i<2;i++)
        {
            digitalWrite(laterales[i],HIGH);
            digitalWrite(centrales[i],LOW);
        }

        mostrar(1); //L

    break;

    case 3: //Centrales

        for(int i=0;i<2;i++)
        {
            digitalWrite(laterales[i],LOW);
            digitalWrite(centrales[i],HIGH);
        }

        mostrar(2); //C

    break;

    }

}

//=====================

void setup()
{

    //Luces

    for(int i=0;i<2;i++)
    {
        pinMode(laterales[i],OUTPUT);
        pinMode(centrales[i],OUTPUT);
    }

    //Display

    for(int i=0;i<7;i++)
    {
        pinMode(display[i],OUTPUT);
    }

    //Botones

    pinMode(BTN_CAMBIO,INPUT_PULLUP);
    pinMode(BTN_APAGADO,INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(BTN_CAMBIO),isrCambio,FALLING);
    attachInterrupt(digitalPinToInterrupt(BTN_APAGADO),isrApagado,FALLING);

    actualizarLuces();

}

//=====================

void loop()
{

    //Cambio de modo

    if(cambio)
    {
        cambio = false;

        if(estado==0)
            estado=1;
        else if(estado==1)
            estado=2;
        else if(estado==2)
            estado=3;
        else
            estado=1;

        actualizarLuces();
    }

    //Apagado

    if(apagado)
    {
        apagado=false;

        estado=0;

        actualizarLuces();
    }

    //Parpadeo de la A cada 500 ms

    if(estado==0)
    {

        if(millis()-tiempo>=500)
        {
            tiempo=millis();

            parpadeo=!parpadeo;

            if(parpadeo)
                mostrar(0); //A
            else
                apagarDisplay();
        }

    }

}