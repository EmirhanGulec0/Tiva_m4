/*
 * LcdLib.c
 *
 *  Created on: Oct 17, 2026
 *      Author: Emirhan
 */

#include "stdint.h"
#include "stdbool.h"

#include "inc/hw_types.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"
#include "inc/tm4c123gh6pm.h"
#include "LcdLib.h"


static void Send30H(){

    GPIOPinWrite(LCD_PORT,LCD_PIN_RS|LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, 0x30);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 4);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);

}

static void Send20H(){

    GPIOPinWrite(LCD_PORT,LCD_PIN_RS|LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, 0x20);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 4);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);

}


static void LcdWriteMode(unsigned char DB4to7_Value){

    GPIOPinWrite(LCD_PORT,LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_RS, 1);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, (DB4to7_Value & 0xf0));
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 4);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);
    SysCtlDelay(1000);



    GPIOPinWrite(LCD_PORT,LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_RS, 1);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, (DB4to7_Value & 0x0f) << 4 );
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 4);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);
    SysCtlDelay(1000);

}



void LcdInit(){


    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    GPIOPinTypeGPIOOutput(LCD_PORT, 0xFF);

    SysCtlDelay(250000);

     Send30H();
     SysCtlDelay(25000);
     Send30H();
     SysCtlDelay(1000);
     Send30H();
     SysCtlDelay(1000);

     Send20H();
     SysCtlDelay(1000);
     LcdFunctionSet(0,1,0);

     LcdDisplayControl(0,0,0);

     LcdClr();
     LcdEntryModeSet(1, 0);

     LcdDisplayControl(1,0,1);



}

void LcdProperty(unsigned char DB4to7_Value){


    GPIOPinWrite(LCD_PORT,LCD_PIN_RS|LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, (DB4to7_Value & 0xf0));
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 4);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);
    SysCtlDelay(1000);


    GPIOPinWrite(LCD_PORT,LCD_PIN_RS|LCD_PIN_RW, 0);
    GPIOPinWrite(LCD_PORT,LCD_PIN_DB4|LCD_PIN_DB5|LCD_PIN_DB6|LCD_PIN_DB7, (DB4to7_Value & 0x0f) << 4 );
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 4);
    SysCtlDelay(1000);
    GPIOPinWrite(LCD_PORT,LCD_PIN_E, 0);
    SysCtlDelay(1000);



}




void LcdFunctionSet(unsigned char DL_Bit,unsigned char N_Bit,unsigned char F_Bit){

    if(DL_Bit==0  &&  N_Bit==0  &&  F_Bit == 0) {
        LcdProperty(0x20);
    }
    else if(DL_Bit==0  &&  N_Bit==0  &&  F_Bit == 1) {
        LcdProperty(0x24);
    }
    else if(DL_Bit==0  &&  N_Bit==1  &&  F_Bit == 0) {
        LcdProperty(0x28);
    }
    else if(DL_Bit==0  &&  N_Bit==1  &&  F_Bit == 1) {
        LcdProperty(0x2C);
    }
    else if(DL_Bit==1  &&  N_Bit==0  &&  F_Bit == 0) {
        LcdProperty(0x30);
    }
    else if (DL_Bit==1  &&  N_Bit==0  &&  F_Bit == 1) {
        LcdProperty(0x34);
    }
    else if (DL_Bit==1  &&  N_Bit==1  &&  F_Bit == 0) {
        LcdProperty(0x38);
    }
    else if (DL_Bit==1  &&  N_Bit==1  &&  F_Bit == 1) {
        LcdProperty(0x3C);



    }

    SysCtlDelay(1000);
}




void LcdReturnHome(){

    LcdProperty(0x02);


}


void LcdClr(void){

    LcdProperty(0x01);
    SysCtlDelay(10000);

}

void LcdEntryModeSet (unsigned char ID_Value, unsigned char SH_Value){

    if(ID_Value == 0 && SH_Value==0){
        LcdProperty(0x04);
    }
    else if(ID_Value == 0 && SH_Value==1){
        LcdProperty(0x05);
    }
    else if(ID_Value == 1 && SH_Value==0){
        LcdProperty(0x06);
    }
    else if (ID_Value == 1 && SH_Value==1){
        LcdProperty(0x07);
    }
    SysCtlDelay(10000);

}

void LcdDisplayControl(unsigned char D_Value,unsigned char C_Value,unsigned char B_Value){

    if(D_Value == 0 && C_Value==0 && B_Value == 0){
        LcdProperty(0x08);
    }
    else if(D_Value == 0 && C_Value==0 && B_Value == 1){
        LcdProperty(0x09);
    }
    else if(D_Value == 0 && C_Value==1 && B_Value == 0){
        LcdProperty(0x0A);
    }
    else if(D_Value == 0 && C_Value==1 && B_Value == 1){
        LcdProperty(0x0B);
    }
    else if(D_Value == 1 && C_Value==0 && B_Value == 0){
        LcdProperty(0x0C);
    }
    else if(D_Value == 1 && C_Value==0 && B_Value == 1){
        LcdProperty(0x0D);
    }
    else if(D_Value == 1 && C_Value==1 && B_Value == 0){
        LcdProperty(0x0E);
    }
    else if(D_Value == 1 && C_Value==1 && B_Value == 1){
        LcdProperty(0x0F);
    }



}




void LcdWrite(unsigned int Lcd_Row,unsigned int Lcd_Column,unsigned char Lcd_Disp_Value){

unsigned char Lcd_Address;

    if(Lcd_Row == 1){

        Lcd_Address = ((Lcd_Column - 0x01) & 0x0F) ;
        Lcd_Address = Lcd_Address | 0x80;

    }
    else if (Lcd_Row == 2){

        Lcd_Address = ((Lcd_Column - 0x01) & 0x0F) + 0x40 ;
        Lcd_Address = Lcd_Address | 0x80;

    }
    else{
        //LCD_ERROR
    }

  LcdProperty(Lcd_Address);
  SysCtlDelay(10000);


  LcdWriteMode(Lcd_Disp_Value);
  SysCtlDelay(10000);




}







