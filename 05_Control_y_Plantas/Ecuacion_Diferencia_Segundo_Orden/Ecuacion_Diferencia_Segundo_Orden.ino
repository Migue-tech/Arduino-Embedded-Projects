#define ADC0pin 12          // Pin del ADC0
#define DAC1pin 10          // Pin del DAC1
#define Tm 500            // ms


void setup() {
  Serial.begin(9600);

}


const float b1=0.03600397683, b2=0.02024554125; // Valores de la función de transferencia
const float a1=1.47273434, a2=0.522568086;
float U = 1, U_1=0, U_2=0;          // Entrada del sistema y retrasos
float Y = 0, Y_1 = 0, Y_2 = 0;    

void loop() {
 
    Y = b1*U_1 - b2*U_2 + a1*Y_1 - a2*Y_2 ;

    U_2 = U_1;                                    // Guardar U(k-2) para el siguiente ciclo
    U_1 = U;                                      // Guardar U(k-1) para el siguiente ciclo
    Y_2 = Y_1;                                    // Guardar Y(k-2) para el siguiente ciclo
    Y_1 = Y;                                      // Guardar Y(k-1) para el siguiente ciclo
    
   Serial.println(Y);

   delay(200);
}
