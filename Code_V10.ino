#include<Servo.h>
#include<SoftwareSerial.h>

#define Motor_RPM 3       			/// turatia motorului PWM 
#define pin_directie 2

Servo Direction;      ///servo directie
Servo ReverseGear;    ///servo marsalier
Servo Gear12;         ///servo treapta viteza 1 si treapta viteza 2
Servo Gear34;         ///servo treapta viteza 3 si treapta viteza 4

///Butoane APLICATIE
SoftwareSerial bt(0,1); /* (Rx,Tx) */	
char comanda;

bool stare_contact=false;
/// Cutie viteze
int ReverseGear_position=90, Gear12_position=90, Gear34_position=90; ///pozitia actuala a fiecarui servo
int Reverse_angle=70, FirstGear_angle=55, SecondGear_angle=100, ThirdGear_angle=80, ForthGear_angle=110;     ///pozitia unghiului a fiecarei viteze CUPLAT
int Reverse_neutral=95, Gear12_neutral=85,Gear34_neutral=95;   ///pozitia in NEUTRU 
int Selected_Gear; ///0=N,1=1,2=2,3=3,4=4,5=R
int Current_Gear;  /// viteza cuplata in acest moment


/// Directie
int Direction_middle_angle=90;            ///pozitia mijlocului directie
int Direction_Right=180,Direction_Left=0;
int  Direction_position;

///Motor
int idle_RPM=120;	 /// viteza motorului la relanti
int Current_RPM;
bool Start=false;
char comanda_previous='N';
///LED
#define LED_Start 4
#define LED_Neutral 7
#define LED_Drive 6
#define LED_Reverse 5

/// VARIABILE DE LEGAT PENTRU APLICATIE: Current_RPM,Selected_Gear,Direction_position

void servo_angle(int start, int end,Servo Name)               /// functie pentru servomotor sa mearga de la unghiul A la unghiul B, cu specificarea numelui
{ 
   if(start < end)
   {
    for (int angle = start; angle <= end; angle++) 
    {
            Name.write(angle);  // Set servo angle
            delay(10);  // Wait for servo to reach the position
    }
   }
  else if(start>end)
  {
     for (int angle = start; angle >= end; angle--) 
     {
          Name.write(angle);  // Set servo angle
          delay(10);  // Wait for servo to reach the position
     }
  }
}
bool safe_to_change()     /// functie care verifica daca cutia este in Neutru
{
  if(ReverseGear_position==Reverse_neutral && Gear12_position==Gear12_neutral && Gear34_position==Gear34_neutral)
  {
    Serial.println("Safe to change");
    return true;
  }
  else
  {
    Serial.println("NOT SAFE to change");
  	Neutral_Gear();
    safe_to_change();
  }
  
}
void Neutral_Gear() /// functie de actionare Neutru cutie de viteze
{
   servo_angle(ReverseGear_position,Reverse_neutral,ReverseGear);
   ReverseGear_position=Reverse_neutral;
   servo_angle(Gear12_position,Gear12_neutral,Gear12);
   Gear12_position=Gear12_neutral;
   servo_angle(Gear34_position,Gear34_neutral,Gear34);
   Gear34_position=Gear34_neutral;

   Serial.println("Gearbox is in Neutral");
   Current_Gear=0;
   return;
}
void First_Gear()
{
  if(Selected_Gear==1 && Current_Gear==1)
  {
     Gear12.write(FirstGear_angle);
  }
  else if(safe_to_change()==true )
  {
      servo_angle(Gear12_position,FirstGear_angle,Gear12);
      Gear12_position=FirstGear_angle;
  }
   
  Current_Gear=1;
  Serial.println("Gearbox is in First Gear");
}
void Second_Gear()
{

	if(Selected_Gear==2 && Current_Gear==2)
  {
     Gear12.write(SecondGear_angle);
  }
  else if(safe_to_change()==true )
  {
      servo_angle(Gear12_position,SecondGear_angle,Gear12);
      Gear12_position=SecondGear_angle;
  }

  Current_Gear=2;
  Serial.println("Gearbox is in Second Gear");
}
void Third_Gear()
{

	if(Selected_Gear==3 && Current_Gear==3)
  {
     Gear34.write(ThirdGear_angle);
  }
  else if(safe_to_change()==true )
  {
      servo_angle(Gear34_position,ThirdGear_angle,Gear34);
      Gear34_position=ThirdGear_angle;
  }
  
  Current_Gear=3;
  Serial.println("Gearbox is in Third Gear");
}
void Forth_Gear()
{

	if(Selected_Gear==4 && Current_Gear==4)
  {
     Gear34.write(ForthGear_angle);
  }
  else if(safe_to_change()==true )
  {
      servo_angle(Gear34_position,ForthGear_angle,Gear34);
      Gear34_position=ForthGear_angle;
  }
  
  Current_Gear=4;
  Serial.println("Gearbox is in Forth Gear");

}
void Reverse_Gear()
{
  
  	if(Selected_Gear==5 && Current_Gear==5)
  {
     ReverseGear.write(Reverse_angle);
  }
  else if(safe_to_change()==true )
  {
      servo_angle(ReverseGear_position,Reverse_angle,ReverseGear);
      ReverseGear_position=Reverse_angle;
  }
  
  Current_Gear=5;
  Serial.println("Gearbox is in Reverse Gear");
}

char Bluetooth()
{		
		comanda='N';
		 if (bt.available())	/* If data is available on serial port */
    {
      	/* Print character received on to the serial monitor */
      comanda=bt.read();
      delay(100);
      return comanda;
    }
}

void CONTACT()
{
      digitalWrite(pin_directie, HIGH);
      
		  if(Start==false && comanda=='p')
      {
      	Neutral_Gear();
        Start=true;
        Current_RPM=idle_RPM;
        analogWrite(Motor_RPM, Current_RPM);
        Serial.println("CONTACT ON");
        delay(10);
      }
      else if(Start==true && comanda=='p')
      { 
        Start=false;
        Current_RPM=0;
        analogWrite(Motor_RPM, Current_RPM);
        Serial.println("CONTACT OFF");
        delay(10);
      }
}

void Gearbox(char comanda)
{
		 					if(comanda=='n')
              {
                  Neutral_Gear();
              }
              else if(comanda=='1')
              {
                  First_Gear();
              }
                else if(comanda=='2')
              {
                  Second_Gear();
              }
                else if(comanda=='3')
              {
                  Third_Gear();
              }
                else if(comanda=='4')
              {
                  Forth_Gear();
              }
                else if(comanda=='R')
              {
                  Reverse_Gear();
              }

}

void Steering(char comanda)
{
		  if(comanda=='d')
        {
          servo_angle( Direction_position,Direction_Right,Direction);
					Direction_position=Direction_Right;
          
          
        }
      else if(comanda=='s')
        {
          servo_angle( Direction_position,Direction_Left,Direction);
          Direction_position=Direction_Left;
          
        }
      else
        {
          servo_angle( Direction_position,Direction_middle_angle,Direction);
          Direction_position=Direction_middle_angle;
          
        }
}


void Acceleration(char comanda)
{
	  if(comanda=='f')															/// acceleration
    {
      if(Current_RPM<=240)
      	Current_RPM+=10;
      Serial.print("RPM increased to: ");
      Serial.println(Current_RPM);
      analogWrite(Motor_RPM, Current_RPM);
    }
    else																					/// decceleration
    {
      if(Current_RPM>idle_RPM)
      	Current_RPM-=10;
      Serial.print("RPM decreased to: ");
      Serial.println(Current_RPM);
      analogWrite(Motor_RPM, Current_RPM);
    }
}

void LED()
{
	 if(Current_Gear==0)                            /// NEUTRAL
   {
   			digitalWrite(LED_Neutral, HIGH);
        digitalWrite(LED_Drive, LOW);
        digitalWrite(LED_Reverse, LOW);
   }
   else if(Current_Gear==5)				              	/// REVERSE
   {
  		  digitalWrite(LED_Neutral, LOW);
        digitalWrite(LED_Drive, LOW);
        digitalWrite(LED_Reverse, HIGH);
   }
   else if(Current_Gear>0 && Current_Gear<5) 		  /// IN GEAR
    {
    		 digitalWrite(LED_Neutral, LOW);
         digitalWrite(LED_Drive, HIGH);
         digitalWrite(LED_Reverse, LOW);
    }
     
     
   if(Start==true)																  	/// LED START
   			 digitalWrite(LED_Start, HIGH);
   else
   			 digitalWrite(LED_Start, LOW);
    
}

void setup() {

  Serial.print("STARTING SETUP");
  
  /// Cutie viteze
  ReverseGear.attach(8);
  Gear12.attach(9);
  Gear34.attach(10);
  Neutral_Gear();
  

  ///Directie
  Direction.attach(11);
  Direction.write(Direction_middle_angle);
  Direction_position=Direction_middle_angle;

  /// Motor
  pinMode(Motor_RPM, OUTPUT);
  pinMode(pin_directie, OUTPUT);
  Current_RPM=0;
  
  /// Bluetooth
  bt.begin(9600);	/* Define baud rate for software serial communication */
  Serial.begin(9600);
  
  /// LED
  pinMode(LED_Start, OUTPUT);
  pinMode(LED_Neutral, OUTPUT);
  pinMode(LED_Drive, OUTPUT);
  pinMode(LED_Reverse, OUTPUT);

  Serial.print("SETUP DONE");
}

void loop() {
			   
      comanda=Bluetooth();
      Serial.write(comanda);
      if(comanda=='p' && comanda!=comanda_previous)
            CONTACT();
      if((comanda=='n' || comanda=='1' || comanda=='2' || comanda=='3' || comanda=='4' || comanda=='R') && Start==true)
            Gearbox(comanda);
      LED();
      if(Start==true)
            Acceleration(comanda);
      Steering(comanda);
      delay(500);
      comanda_previous=comanda;
      
}