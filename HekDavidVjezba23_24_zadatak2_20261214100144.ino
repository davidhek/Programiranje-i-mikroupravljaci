#define tipkalo1 2
#define tipkalo2 3
#define crvenaLED 11
#define zutaLED 10
#define zelenaLED 9

bool stanjeT1;
bool stanjeT2;
bool zadnjeStanjeTipkalo1 = HIGH;
byte rezimRada = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(tipkalo1, INPUT_PULLUP);
  pinMode(tipkalo2, INPUT_PULLUP);
  pinMode(crvenaLED, OUTPUT);
  pinMode(zutaLED, OUTPUT);
  pinMode(zelenaLED, OUTPUT);

  digitalWrite(crvenaLED, LOW);
  digitalWrite(zutaLED, LOW);
  digitalWrite(zelenaLED, LOW);
}


void loop() {
  // put your main code here, to run repeatedly:
  stanjeT1 = digitalRead(tipkalo1);
  stanjeT2 = digitalRead(tipkalo2);
  if (stanjeT2 == LOW) {
    rezimRada = 0;
  }
  if (stanjeT1 == LOW && zadnjeStanjeTipkalo1 == HIGH) {
    rezimRada = (rezimRada + 1) % 4;
  }
  zadnjeStanjeTipkalo1 = stanjeT1;
  Serial.print("rezim rada: ");
  Serial.println(rezimRada);
  delay(150);

  switch (rezimRada) {
    case 0:
      digitalWrite(zelenaLED, LOW);
      digitalWrite(zutaLED, LOW);
      digitalWrite(crvenaLED, LOW);
      Serial.println("Rezim 0=ISKLJUCENO");
      break;
    case 1:
      digitalWrite(zelenaLED, HIGH);
      digitalWrite(zutaLED, LOW);
      digitalWrite(crvenaLED, LOW);
      Serial.println("Rezim 1=EKO RAD");
      break;
    case 2:
      digitalWrite(zelenaLED, LOW);
      digitalWrite(zutaLED, HIGH);
      digitalWrite(crvenaLED, LOW);
      Serial.println("Rezim 2=POJACANI RAD");
      break;
    case 3:
      digitalWrite(zelenaLED, LOW);
      digitalWrite(zutaLED, LOW);
      digitalWrite(crvenaLED, HIGH);
      Serial.println("Rezim 3=MAKSIMALNO OPTERECENJE");
      break;
    default:
      digitalWrite(zelenaLED, HIGH);
      digitalWrite(zutaLED, HIGH);
      digitalWrite(crvenaLED, HIGH);
      Serial.println("nepoznati rezim");
      break;
  }
}
