#include <reg51.h>

// Device pins
sbit Fan = P2^0;
sbit Light = P2^1;
sbit LED = P2^2;
sbit BUZZER = P2^3;

// I2C pins
sbit SDA = P1^0;
sbit SCL = P1^1;

// Keypad rows and columns
sbit R1 = P3^0;
sbit R2 = P3^1;
sbit R3 = P3^2;
sbit R4 = P3^3;
sbit C1 = P3^4;
sbit C2 = P3^5;
sbit C3 = P3^6;
sbit C4 = P3^7;

// LCD address
#define LCD_ADDR 0x4E

char command;
bit newCommand = 0;
bit isBlinking = 0;
unsigned int blinkCounter = 0;
bit ledState = 0;

// ----------------- Delay Function -----------------
void delay(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 1275; j++);
}

// ----------------- I2C Functions -----------------
void I2C_Start() {
    SDA = 1; SCL = 1; delay(1);
    SDA = 0; delay(1);
    SCL = 0;
}

void I2C_Stop() {
    SDA = 0; SCL = 1; delay(1);
    SDA = 1;
}

void I2C_Write(unsigned char dat) {
    unsigned char i;
    for(i = 0; i < 8; i++) {
        SDA = (dat & 0x80) ? 1 : 0;
        SCL = 1; delay(1);
        SCL = 0;
        dat <<= 1;
    }
    SDA = 1;
    SCL = 1; delay(1);
    SCL = 0;
}

// ----------------- LCD Functions -----------------
void lcd_send_cmd(unsigned char cmd) {
    unsigned char upper, lower, temp;
    upper = cmd & 0xF0;
    lower = (cmd << 4) & 0xF0;

    I2C_Start();
    I2C_Write(LCD_ADDR);

    temp = upper | 0x0C;
    I2C_Write(temp);
    temp = upper | 0x08;
    I2C_Write(temp);

    temp = lower | 0x0C;
    I2C_Write(temp);
    temp = lower | 0x08;
    I2C_Write(temp);

    I2C_Stop();
}

void lcd_send_data(unsigned char dat) {
    unsigned char upper, lower, temp;
    upper = dat & 0xF0;
    lower = (dat << 4) & 0xF0;

    I2C_Start();
    I2C_Write(LCD_ADDR);

    temp = upper | 0x0D;
    I2C_Write(temp);
    temp = upper | 0x09;
    I2C_Write(temp);

    temp = lower | 0x0D;
    I2C_Write(temp);
    temp = lower | 0x09;
    I2C_Write(temp);

    I2C_Stop();
}

void lcd_init() {
    delay(50);
    lcd_send_cmd(0x33);
    lcd_send_cmd(0x32);
    lcd_send_cmd(0x28);
    lcd_send_cmd(0x0C);
    lcd_send_cmd(0x06);
    lcd_send_cmd(0x01);
    delay(5);
}

void lcd_clear() {
    lcd_send_cmd(0x01);
    delay(5);
}

void lcd_set_cursor(unsigned char row, unsigned char col) {
    if(row == 1)
        lcd_send_cmd(0x80 + (col-1));
    else if(row == 2)
        lcd_send_cmd(0xC0 + (col-1));
}

void lcd_print(char *str) {
    while(*str) {
        lcd_send_data(*str++);
    }
}

// ----------------- Keypad Functions -----------------
char keypad_scan() {
    char key = 0;
    P3 = 0xF0;

    if((P3 & 0xF0) != 0xF0) {
        delay(20);
        if((P3 & 0xF0) != 0xF0) {
            R1=0; R2=R3=R4=1;
            if(C1==0) key='1';
            else if(C2==0) key='2';
            else if(C3==0) key='3';
            else if(C4==0) key='A';

            R2=0; R1=R3=R4=1;
            if(C1==0) key='4';
            else if(C2==0) key='5';
            else if(C3==0) key='6';
            else if(C4==0) key='B';

            R3=0; R1=R2=R4=1;
            if(C1==0) key='7';
            else if(C2==0) key='8';
            else if(C3==0) key='9';
            else if(C4==0) key='C';

            R4=0; R1=R2=R3=1;
            if(C1==0) key='*';
            else if(C2==0) key='0';
            else if(C3==0) key='#';
            else if(C4==0) key='D';

            while((P3 & 0xF0) != 0xF0);
            delay(20);
        }
    }
    return key;
}

// ----------------- Serial Communication -----------------
void SerialBegin() {
    TMOD = 0x20;
    SCON = 0x50;
    TH1 = 0xFD;
    TR1 = 1;
    ES = 1;
    EA = 1;
}

void SerialPrintln(char *str) {
    while(*str) {
        SBUF = *str++;
        while(!TI);
        TI = 0;
    }
    SBUF = '\n';
    while(!TI);
    TI = 0;
}

void serial_ISR(void) interrupt 4 {
    if(RI) {
        command = SBUF;
        RI = 0;
        newCommand = 1;
    }
}

// ----------------- Main Program -----------------
void main() {
    char key;
    P2 = 0xFF; // Turn off all devices

    SerialBegin();
    lcd_init();
    lcd_clear();
    lcd_set_cursor(1, 1);
    lcd_print("HELLO DR_ANAS");
    delay(50);

    while(1) {
        if(newCommand) {
            newCommand = 0;
            if(command == '1') { Fan=0; lcd_clear(); lcd_print("Fan ON"); }
            else if(command == '2') { Fan=1; lcd_clear(); lcd_print("Fan OFF"); }
            else if(command == '3') { Light=0; lcd_clear(); lcd_print("Light ON"); }
            else if(command == '4') { Light=1; lcd_clear(); lcd_print("Light OFF"); }
            else if(command == '5') { isBlinking=1; lcd_clear(); lcd_print("LED Blinking"); }
            else if(command == '6') { isBlinking=0; LED=1; lcd_clear(); lcd_print("LED OFF"); }
            else if(command == '7') { BUZZER=0; lcd_clear(); lcd_print("BUZZER ON"); }
            else if(command == '8') { BUZZER=1; lcd_clear(); lcd_print("BUZZER OFF"); }
        }

        key = keypad_scan();
        if(key) {
            if(key == '1') { Fan=0; lcd_clear(); lcd_print("Fan ON"); }
            else if(key == '2') { Fan=1; lcd_clear(); lcd_print("Fan OFF"); }
						else if(key == '4') { Light=0; lcd_clear(); lcd_print("LIGHT ON"); }
            else if(key == '5') { Light=1; lcd_clear(); lcd_print("LIGHT OFF"); }
            else if(key == '7') { isBlinking=1; lcd_clear(); lcd_print("LED Blinking"); }
            else if(key == '8') { isBlinking=0; LED=1; lcd_clear(); lcd_print("LED OFF"); }
            else if(key == '*') { BUZZER=0; lcd_clear(); lcd_print("BUZZER ON"); }
            else if(key == '0') { BUZZER=1; lcd_clear(); lcd_print("BUZZER OFF"); }
						
						else if(key == '3') { lcd_clear(); lcd_print("3MO_KIMO #1"); }
						else if(key == '6') { lcd_clear(); lcd_print("MOO"); }
						else if(key == '9') { lcd_clear(); lcd_print("SAIOF"); }
						else if(key == '#') { lcd_clear(); lcd_print("3BOOD"); }
						else if(key == 'A') { lcd_clear(); lcd_print("MERO"); }
						else if(key == 'B') { lcd_clear(); lcd_print("3SOOMY"); }
						else if(key == 'C') { lcd_clear(); lcd_print("ABO_7MEED"); }
						else if(key == 'D') { lcd_clear(); lcd_print("EL3NEED"); }
						
            delay(300);
        }

        if(isBlinking) {
            blinkCounter++;
            if(blinkCounter >= 10000) {
                blinkCounter = 0;
                ledState = !ledState;
                LED = ledState ? 0 : 1;
            }
        }
    }
}
