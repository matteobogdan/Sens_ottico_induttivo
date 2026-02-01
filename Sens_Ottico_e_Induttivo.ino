//sens_ottico
#define SensorPin1 6
#define LedPin1 2
//sens_induttivo
#define SensorPin2 4
#define LedPin2 7
#define LedPin_errore 9
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  //sens_ottico
  pinMode(SensorPin1, INPUT);
  pinMode(LedPin1, OUTPUT);// led da gestire come output 
  //sens_induttivo
  pinMode(SensorPin2, INPUT);
  pinMode(LedPin2, OUTPUT);// led da gestire come output 

  //led errore
  pinMode(LedPin_errore, OUTPUT);// led da gestire come output 

}

void loop() {
  // put your main code here, to run repeatedly:
  delay(500);
  int SensorInput1 = digitalRead(SensorPin1);  //lettura digitale dal sensore di prossimita inserita in una variabile int "SensorInput"
  int SensorInput2 = digitalRead(SensorPin2); 
  if(SensorInput1==LOW) {  //quando il sensore vede un oggetto, chiude l’interruttore, il pin va a 0 (LOW), sens ottico ha rilevato qualcosa
   digitalWrite(LedPin1, HIGH);
   digitalWrite(LedPin_errore, LOW);
    if(SensorInput2==HIGH){  //ciclo per quando è presente anche l'oggeto metallico
    Serial.print("SensorInput");
    Serial.print(" = ");
    Serial.println("Oggetto Presente e metallico");
    digitalWrite(LedPin2, HIGH);
    }
    else{  
    Serial.print("SensorInput");
    Serial.print(" = ");
    Serial.println("Oggetto Presente ma non metallico");
    digitalWrite(LedPin2, LOW);
    }  
  }
  else{ //Sensore ottico non legge
    digitalWrite(LedPin1, LOW);  //led 1 ottico sempre spento in questo else
    if(SensorInput2==HIGH){    //errore probabile malfunzionamento sens ottico
    Serial.print("SensorInput");
    Serial.print(" = ");
    Serial.println("Errore controllare Sensore ottico");
    digitalWrite(LedPin2, HIGH);
    digitalWrite(LedPin_errore, HIGH);  //led avvertimento giallo lampeggiante
    delay(500);
    digitalWrite(LedPin_errore, LOW);

    }
    else{  //non ci sono rilevazioni ne ottiche ne induttive
      digitalWrite(LedPin2, LOW);
      Serial.println("Oggetto Assente ");
      digitalWrite(LedPin_errore, LOW);
    } 
  }


}
