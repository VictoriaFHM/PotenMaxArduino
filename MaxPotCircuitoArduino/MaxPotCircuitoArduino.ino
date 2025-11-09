const int analogPin = A0;

// Valor de la resistencia fija en serie (en ohmios)
const float R_SERIE = 1000.0;   // 👈 CAMBIA esto al valor real (ej: 1000 = 1kΩ)

// Voltaje de referencia (normalmente 5V en Arduino UNO)
const float V_SUPPLY = 5.0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  // Leer el ADC (0..1023)
  int raw = analogRead(analogPin);

  // Convertir a voltaje en el nodo entre R_SERIE y RL
  float V_nodo = raw * (V_SUPPLY / 1023.0);   // 0..5 V aprox

  // Evitar división por cero si V_nodo ≈ V_SUPPLY
  float RL;

  if (V_nodo >= V_SUPPLY - 0.01) {
    // Muy cerca de 5V → la resistencia de carga es muy grande
    RL = 1e9;  // algo enorme simbólico
  } else if (V_nodo <= 0.01) {
    // Muy cerca de 0V → la resistencia de carga es muy pequeña
    RL = 0.0;
  } else {
    // Fórmula: RL = (V_nodo * R_SERIE) / (V_SUPPLY - V_nodo)
    RL = (V_nodo * R_SERIE) / (V_SUPPLY - V_nodo);
  }

  // Para que también veas el voltaje, por si quieres debug
  Serial.print("V_nodo = ");
  Serial.print(V_nodo, 3);
  Serial.print(" V;  RL ≈ ");
  Serial.print(RL, 1);
  Serial.println(" ohms");

  delay(100); // 10 lecturas por segundo
}
