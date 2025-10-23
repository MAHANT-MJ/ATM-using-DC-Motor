#include <reg51.h>
#define lcd P2

sbit rs = P2^0;
sbit rw = P2^1;
sbit en = P2^2;

sbit motor1 = P3^0;
sbit motor2 = P3^1;
sbit buzzer = P3^2;
sbit sw = P3^3;

sbit R1 = P1^0;
sbit R2 = P1^1;
sbit R3 = P1^2;
sbit R4 = P1^3;
sbit C1 = P1^4;
sbit C2 = P1^5;
sbit C3 = P1^6;

unsigned char keypad[4][3] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

char password[4] = {'1','2','3','4'};
char entered[4];
unsigned char i=0;

//---------------- Delay ----------------//
void delay(unsigned int t){
  unsigned int x,y;
  for(x=0;x<t;x++)
    for(y=0;y<1275;y++);
}

//---------------- LCD Functions ----------------//
void lcd_cmd(unsigned char c){
  lcd = (c & 0xF0);
  rs = 0; rw = 0; en = 1;
  delay(2); en = 0;
  lcd = ((c<<4) & 0xF0);
  rs = 0; rw = 0; en = 1;
  delay(2); en = 0;
}

void lcd_data(unsigned char d){
  lcd = (d & 0xF0);
  rs = 1; rw = 0; en = 1;
  delay(2); en = 0;
  lcd = ((d<<4) & 0xF0);
  rs = 1; rw = 0; en = 1;
  delay(2); en = 0;
}

void lcd_init(){
  lcd_cmd(0x02);
  lcd_cmd(0x28);
  lcd_cmd(0x0C);
  lcd_cmd(0x06);
  lcd_cmd(0x01);
}

void lcd_string(char *s){
  while(*s)
    lcd_data(*s++);
}

//---------------- Keypad Read ----------------//
char read_key(){
  C1=C2=C3=1;
  while(1){
    R1=0; R2=R3=R4=1;
    if(!C1){delay(20); while(!C1); return keypad[0][0];}
    if(!C2){delay(20); while(!C2); return keypad[0][1];}
    if(!C3){delay(20); while(!C3); return keypad[0][2];}
    
    R2=0; R1=R3=R4=1;
    if(!C1){delay(20); while(!C1); return keypad[1][0];}
    if(!C2){delay(20); while(!C2); return keypad[1][1];}
    if(!C3){delay(20); while(!C3); return keypad[1][2];}
    
    R3=0; R1=R2=R4=1;
    if(!C1){delay(20); while(!C1); return keypad[2][0];}
    if(!C2){delay(20); while(!C2); return keypad[2][1];}
    if(!C3){delay(20); while(!C3); return keypad[2][2];}
    
    R4=0; R1=R2=R3=1;
    if(!C1){delay(20); while(!C1); return keypad[3][0];}
    if(!C2){delay(20); while(!C2); return keypad[3][1];}
    if(!C3){delay(20); while(!C3); return keypad[3][2];}
  }
}

//---------------- Main Program ----------------//
void main(){
  lcd_init();
  motor1 = 0; motor2 = 0; buzzer = 0;
  
  lcd_string("Enter Password:");
  lcd_cmd(0xC0);
  
  while(1){
    char key = read_key();
    lcd_data('*');
    entered[i++] = key;
    
    if(i == 4){
      unsigned char j, correct = 1;
      for(j=0;j<4;j++){
        if(entered[j] != password[j]){
          correct = 0;
          break;
        }
      }
      lcd_cmd(0x01);
      if(correct){
        lcd_string("Access Granted");
        motor1 = 1; motor2 = 0;  // Motor rotates
        buzzer = 0;
      }else{
        lcd_string("Wrong Password");
        buzzer = 1;
        motor1 = motor2 = 0;
        delay(300);
        buzzer = 0;
      }
      delay(1000);
      lcd_cmd(0x01);
      lcd_string("Enter Password:");
      lcd_cmd(0xC0);
      i = 0;
    }

    if(sw == 0){ // Manual stop switch
      motor1 = 0;
      motor2 = 0;
      lcd_cmd(0x01);
      lcd_string("Motor Stopped");
      delay(1000);
      lcd_cmd(0x01);
      lcd_string("Enter Password:");
      lcd_cmd(0xC0);
    }
  }
}
