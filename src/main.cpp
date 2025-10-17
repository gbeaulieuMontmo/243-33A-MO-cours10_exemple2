//Exemple d'utilisation du timer1 pour faire clignoter une LED à une fréquence de 2Hz
//Utilisation des interruptions matérielles du microcontrôleur
#include <Arduino.h>
#include <bits_manip.h>

#define DEL PB7 //Pin 13 sur une carte Arduino
#define SIGNAL_PIN PB6 //Pin 12 sur une carte Arduino 

//Variable globale pour stocker la valeur de départ du timer1
//ici la variable n'est pas volatile car elle n'est pas modifiée dans l'interruption
//seulement lue.
int timer1_valeur;


void setup()
{
  DDRB |= (1 << DEL); //On configure la pin de la LED comme sortie
  DDRB |= (1 << SIGNAL_PIN); //On configure la pin du signal comme sortie
  
  noInterrupts(); //On désactive les interruptions pour éviter les conflits durant la configuration du timer1
  TCCR1A = 0; //On mets la configuration du timer1 à 0
  TCCR1B = 0; //On mets la configuration du timer1 à 0

  //Calcul de la valeur du timer1
  //Fréquence CPU 16Mhz
  //Diviseur programmable choisi 256
  //16*10^6 / 256 = 62500
  //Fréquence voulu = 4Hz
  //62500 / 4 = 15625
  //Nous devons donc compter 15625 fois avant l'interruption
  //Comme le timer1 (16 bits) peut compter jusqu'à 65535 nous allons démarrer le timer
  //a une certaine valeur pour que celui-ci compter jusqu'à 65536 -> (0) avant de
  //déborder ce qui activera une interruption de débordement. 
  //65536 - 15625 = 49911
  timer1_valeur = 49911;
  
  TCNT1 = timer1_valeur;    // on charge le timer avec la valeur trouvée
  TCCR1B |= (1 << CS12);    // on active le diviseur programmable (256) avec la valeur choisi plus haut.
                               //TCCR1B |= ((1 << CS10) | (1 << CS11) | (1 << CS12));
  TIMSK1 |= (1 << TOIE1);   // On active l'interruption de débordement
  interrupts();             // On réactive les interruptions
}

//Routine d'interruption d'overflow attachée au timer1
ISR(TIMER1_OVF_vect)
{
  //La lumière sera donc allumer à chaque demi cycle donc 4Hz/2 = 2Hz
  //1/2Hz = 0.5 secondes elle clignotera donc à chaque demi secondes.
  TCNT1 = timer1_valeur;   // on charge le timer avec la valeur trouvée
  PORTB = flipBit(PORTB, DEL);  //On fait clignoter la LED

  //On fait aussi clignoter le signal de test pour l'observer à l'oscilloscope
  PORTB = flipBit(PORTB, SIGNAL_PIN); 
}

void loop()
{
 //Rien à faire ici tout est géré par l'interruption
}
