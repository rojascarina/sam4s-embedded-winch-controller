#include <board.h>
#include <sysclk.h>
#include <stdio.h>
#include "stdio_serial.h"


#define CHAR_COUNT 3


// GPIO Registers
#define PORTA_PIO_PDR		*(volatile int *) 0x400E0E04
#define PORTA_PIO_ABCDSR1	*(volatile int *) 0x400E0E70
#define PORTA_PIO_ABCDSR2	*(volatile int *) 0x400E0E74

#define PORTB_PIO_PER		*(volatile int *) 0x400E1000
#define PORTB_PIO_PDR		*(volatile int *) 0x400E1004
#define PORTB_PIO_OER		*(volatile int *) 0x400E1010
#define PORTB_PIO_ODR		*(volatile int *) 0x400E1014
#define PORTB_PIO_SODR		*(volatile int *) 0x400E1030
#define PORTB_PIO_CODR		*(volatile int *) 0x400E1034
#define PORTB_PIO_ODSR		*(volatile int *) 0x400E1038
#define PORTB_PIO_PDSR		*(volatile int *) 0x400E103C
#define PORTB_PIO_ABCDSR1	*(volatile int *) 0x400E1070
#define PORTB_PIO_ABCDSR2	*(volatile int *) 0x400E1074

#define PORTC_PIO_PER		*(volatile int *) 0x400E1200
#define PORTC_PIO_PDR		*(volatile int *) 0x400E1204
#define PORTC_PIO_OER		*(volatile int *) 0x400E1210
#define PORTC_PIO_ODR		*(volatile int *) 0x400E1214
#define PORTC_PIO_SODR		*(volatile int *) 0x400E1230
#define PORTC_PIO_CODR		*(volatile int *) 0x400E1234
#define PORTC_PIO_ODSR		*(volatile int *) 0x400E1238
#define PORTC_PIO_PDSR		*(volatile int *) 0x400E123C
#define PORTC_PIO_IER		*(volatile int *) 0x400E1240
#define PORTC_PIO_ISR		*(volatile int *) 0x400E124C
#define PORTC_PIO_AIMER		*(volatile int *) 0x400E12B0
#define PORTC_PIO_REHLSR	*(volatile int *) 0x400E12D4

// UART 0 Registers
#define UART0_CR			*(volatile int *) 0x400E0600
#define UART0_MR			*(volatile int *) 0x400E0604
#define UART0_SR			*(volatile int *) 0x400E0614
#define UART0_RHR			*(volatile int *) 0x400E0618
#define UART0_THR			*(volatile int *) 0x400E061C
#define UART0_BRGR			*(volatile int *) 0x400E0620

// UART Control Register bits
#define UART_CR_TXDIS		0x80
#define UART_CR_TXEN		0x40
#define UART_CR_RXDIS		0x20
#define UART_CR_RXEN		0x10
#define UART_CR_RSTTX		0x08
#define UART_CR_RSTRX		0x04

// UART Mode Register bits
#define UART_MR_NOPARITY	0x800

// UART Status Register bits
#define UART_SR_TXRDY		0x02
#define UART_SR_RXRDY		0x01

// SPI Registers
#define SPI_CR				*(volatile int *) 0x40008000
#define SPI_MR				*(volatile int *) 0x40008004
#define SPI_RDR				*(volatile int *) 0x40008008
#define SPI_TDR				*(volatile int *) 0x4000800C
#define SPI_SR				*(volatile int *) 0x40008010
#define SPI_CSR0			*(volatile int *) 0x40008030

// SPI Control Register bits
#define SPI_CR_SPIEN		0x01

// SPI Mode Register bits
#define SPI_MR_MSTR			0x01

// SPI Status Register bits
#define SPI_SR_TDRE			0x02
#define SPI_SR_RDRF			0x01

// ADC Registers
#define ADC_CR				*(volatile int *) 0x40038000
#define ADC_MR				*(volatile int *) 0x40038004
#define ADC_CHER			*(volatile int *) 0x40038010
#define ADC_CHDR			*(volatile int *) 0x40038014
#define ADC_CHSR			*(volatile int *) 0x40038018
#define ADC_ISR				*(volatile int *) 0x40038030
#define ADC_CDR0			*(volatile int *) 0x40038050
#define ADC_ACR				*(volatile int *) 0x40038094

// ADC Control Register Bits
#define ADC_START			0x02
#define ADC_SWRST			0x01

// ADC Mode Register Bits
#define ADC_TRANSFER		0x20000000
#define ADC_PRESCAL			PRESCAL_VALUE * 0x100
#define ADC_LOWRES			0x10
#define PRESCAL_VALUE		0x02			// <---- Change this value to change prescaler

// ADC Channel Enable Register Bits
#define ADC_EN_CH0			0x01

// ADC Channel Disable Register Bits
#define ADC_DIS_CH0			0x01

// ADC Channel Status Register Bits
#define ADC_STAT_CH0		0x01

// ADC Analog Control Register Bits
#define ADC_IRCE			0x04
#define ADC_FORCEREF		0x80000

// Timer 0 channel 0 registers
#define TC_CCR0_CH0			*(volatile int *) 0x40010000
#define TC_CMR0_CH0			*(volatile int *) 0x40010004
#define TC_CVR0_CH0			*(volatile int *) 0x40010010
#define TC_RA0_CH0			*(volatile int *) 0x40010014
#define TC_RB0_CH0			*(volatile int *) 0x40010018
#define TC_RC0_CH0			*(volatile int *) 0x4001001C
#define TC_SR0_CH0			*(volatile int *) 0x40010020
#define TC_IER0_CH0			*(volatile int *) 0x40010024
#define TC_IDR0_CH0			*(volatile int *) 0x40010028
#define TC_IMR0_CH0			*(volatile int *) 0x4001002C

// Timer 0 Channel 0 Channel Control Register Bits
#define CCR_SWTRG			0x04
#define CCR_CLKDIS			0x02
#define CCR_CLKEN			0x01

// Timer 0 Channel 0 Channel Mode Register Bits
#define CMR_WAVE_EN			0x8000
#define CMR_WAVE_SEL		0x4000
#define CMR_DIV_32			0x02

// Timer 0 Channel 0 Status Register Bits
#define SR_CPCS				0x10

// Timer 0 Channel 0 Interrupt Enable/Disable/Mask Register Bits
#define INT_CPCS			0x10

// PWM Module 0
#define PWM_CLK				*(volatile int *) 0x40020000
#define PWM_ENA				*(volatile int *) 0x40020004
#define PWM_DIS				*(volatile int *) 0x40020008
#define PWM_SR				*(volatile int *) 0x4002000C
#define PWM_CMR0			*(volatile int *) 0x40020200
#define PWM_CDTY0			*(volatile int *) 0x40020204
#define PWM_CDTYUPD0		*(volatile int *) 0x40020208
#define PWM_CPRD0			*(volatile int *) 0x4002020C
#define PWM_CPRDUPD0		*(volatile int *) 0x40020210
#define PWM_CCNT0			*(volatile int *) 0x40020214


#define CHID0				0x01
#define Y_CENTRAL_VALUE		0x200
#define Y_DEADZONE   0x002


// Function prototypes
void PutCharacter (unsigned char ch);
void gpio_init();
void uart0_init();
void uart1_init();
void spi_init();
unsigned char GetCharacter(void);
void PutCharacter (unsigned char ch);
void delay_ms(unsigned short delay_time);
void delay_us(unsigned short delay_time);
void PutString(unsigned char string[]);
void spi_joystick_exchange();
void atod_init();
void pwm_init();
void timer_init();


// Global variables
unsigned short ms_counter;
unsigned short sa_counter;
unsigned short x_position, y_position;
unsigned char buttons;



int main(void)
{
	// Declare variables
	unsigned short adc_data;
	unsigned int old_count;
	unsigned short task25_count;
	unsigned short task10_count;
	unsigned short task5_count;
	unsigned short task1_count;
	unsigned char print_buffer[24];
	unsigned int delta_count;
	unsigned int whole_rpm;
	unsigned int fractional_RPM;
	unsigned int  delta_cpm;
	
	// Initialize the old count
	old_count = 0;
	
	// Initialize the clock
	sysclk_init();
	board_init();
	
	// Initialize the GPIO modules
	gpio_init();
	
	// Initialize UART0 to 9600, 8n N, 1
	uart0_init();
	
	// Initialize UART0 to 115200, 8n N, 1
	uart1_init();
	
	// Initialize the SPI module
	spi_init();
	
	// Initialize the Analog to Digital Converter module
	atod_init();
	
	// Initialize the PWM module
	pwm_init();
	
	// Initialize the Timer module (with a timer interrupt0
	timer_init();
	
	
	//Print static text on the LCD
	PutString("\x1b[j");
	
	//LCD line 0
	PutString("\x1b[0;0H");
	PutString("SA:");
	PutString("\x1b[0;8H");
	PutString("Delta:");
	
	//LCD line 1
	PutString("\x1b[1;0H");
	PutString("SP:");
	
	
	
	// Initialize the millisecond counter
	ms_counter = 0x00;
	sa_counter = 0x00;
	
	
	while(true)
	{
		// 50 hz block
		if (ms_counter >= 20)
		{
			// Read the ADC channel0
			adc_data = ADC_CDR0;
			
			//start the next conversion
			ADC_CR = ADC_START;
			
			// Divide the A/D value by 8 to match
			// the joystick and the PWM signal
			adc_data = adc_data/8;
			
			//increment the individual task counter
			//at a rule of 50 Hz instead of 1kHz
			task25_count++;
			task10_count++;
			task5_count++;
			task1_count++;
			
			//Reset the ms_counter
			ms_counter = 0x00;
		}
		
		// task25 (25 Hz block) - PART A
		if(task25_count >= 2)
		{
			// Get the latest dat form the joystick
			spi_joystick_exchange();
			
			// center y around midpoint
			if(y_position >= Y_CENTRAL_VALUE){
				// Convert the y_position value to the range 0x00 - 0x1FF
				y_position = y_position - Y_CENTRAL_VALUE;
				PORTC_PIO_CODR = 0x00100000;    // CCW
				
				}else{
				// Convert the y_position value to the range 0x00 - 0x1FF
				y_position = Y_CENTRAL_VALUE - y_position;
				PORTC_PIO_SODR = 0x00100000;    // CW
			}
			
			
			//min for pwm duty
			if (y_position >= adc_data){
				PWM_CDTYUPD0 = adc_data;
				}else{
				PWM_CDTYUPD0 = y_position;
			}
			
			// Reset this task counter
			task25_count = 0x00;
		}
		
		
		//task10 (10 Hz block) - PART B
		if (task10_count >= 5)
		{
			
			// Move the cursor to the correct location on line 0
			//    (value prints at row 0, column 3)
			PutString("\x1b[0;3H");

			// Build a formatted string with the shaft encoder value
			sprintf(print_buffer, "%04X", sa_counter);

			// Display the current shaft encoder count on line 0
			PutString(print_buffer);

			// Reset this task counter
			task10_count = 0x00;
		}
		
		
		
		// task5 (5 Hz block) - PART C
		if (task5_count >= 10)
		{
			
			// direction from PC20
			if(PORTC_PIO_PDSR & 0x00100000)
			{
				delta_count = old_count - sa_counter;
				}else{
				delta_count = sa_counter - old_count;
			}
			// update old_count for next time
			old_count = sa_counter;
			
			// Move the cursor to the correct location on line 0
			PutString("\x1b[0;14H");
			
			// Build a formatted string with the delta_count value
			sprintf(print_buffer, "%02x", delta_count);
			
			// Display the delta_count value on line0
			PutString(print_buffer);
			
			// Convert delta_count in 200 ms
			delta_cpm = delta_count * 300;
			
			// Convert counts per minute to whole RPM
			whole_rpm = delta_cpm / 160;
			fractional_RPM = ((delta_cpm % 160) * 10) / 160;
			
			
			// Move the cursor to the correct location on line 1
			PutString("\x1b[1;3H");
			
			// Build a formatted string with the RPM value
			sprintf(print_buffer, "%03d.%d RPM", whole_rpm, fractional_RPM);
			
			//Display the RPM value on line1
			PutString(print_buffer);
			
			// CW/CCW text after the RPM
			if (PORTC_PIO_ODSR & 0x00100000){
				PutString("\x1b[1;13H");
				PutString("CCW");
				}else{
				PutString("\x1b[1;13H");
				PutString(" CW");
			}
			
			task5_count = 0;
		}
		
		
		
		// task1 (1 Hz block) - PART D
		if(task1_count >= 50){
			// Toggle the LED on Port C, bit 23
			if(PORTC_PIO_ODSR & 0x00800000)
			{
				PORTC_PIO_CODR = 0x00800000;
			}else
			{
				PORTC_PIO_SODR = 0x00800000;
			}
			
			task1_count = 0;
			
		}
		
	}

	
}



// Interrupt service routines go here

/* timer0 ISR */
void TC0_Handler(void)
{
	//read status register (clears the interrupts)
	unsigned short triggered_ints = TC_SR0_CH0;
	
	// increment counter if RC compare triggered
	if(triggered_ints & SR_CPCS){
		ms_counter++;
	}
}// end timer0 ISR


/* Port C, bit 24 ISR */
void PIOC_Handler(void)
{
	// Declare variables
	unsigned short portc_status;
	
	// Read the Interrupt Status Register (this also clears the interrupt)
	portc_status = PORTC_PIO_ISR;
	
	// Check the motor direction signal
	if (PORTC_PIO_ODSR & 0x00100000) {
		// decrement the SA counter for CW
		sa_counter--;
		} else {
		// increment SA the counter for CCW
		sa_counter++;
	}
}  // end of Port C ISR


// user subroutines go here

void timer_init()
{
	// enable the peripheral clock for TC0
	sysclk_enable_peripheral_clock(ID_TC0);
	
	// enable waveform mode and divide the peripheral clock by 32 (120,000,000/32 = 3,750,000)
	TC_CMR0_CH0 = CMR_DIV_32 + CMR_WAVE_EN + CMR_WAVE_SEL;
	
	// load the Register Compare (RC) register with a value to interrupt every 1 ms
	TC_RC0_CH0 = 3750;
	
	// enable the Register Compare interrupt
	TC_IER0_CH0 = INT_CPCS;
	
	// enable interrupts for timer0
	NVIC_EnableIRQ(TC0_IRQn);
	
	// enable timer0
	TC_CCR0_CH0 = CCR_CLKEN + CCR_SWTRG;
}


void pwm_init() {
	
	// Assign a clock signal to this peripheral.
	pmc_enable_periph_clk(ID_PWM);
	
	// Set up for CLKA to be MCLK / 32 / 3 = 1.25 MHz
	PWM_CLK = 0x05*0x100 + 3;
	// Set up the PWM to use CLKA
	PWM_CMR0 = 0x0B;
	// Set up the period to be around 0.4 msec (2.5 kHz) by setting CPRD = 511
	// CLKA / CPRD = 1.25 MHz / 511 = 2446.18 Hz
	PWM_CPRD0 = 0x1FF;
	// Set up for a 0% duty cycle to start
	PWM_CDTY0 = 0;
	// Enable the PWM Module
	PWM_ENA = CHID0;
}


void atod_init() {
	
	// Assign a clock signal to this peripheral
	pmc_enable_periph_clk(ID_ADC);
	
	// Set the transfer bits to 2 in the Mode Register <MUST ALWAYS BE DONE>
	ADC_MR = ADC_TRANSFER + ADC_PRESCAL;
	// Enable channel 0 of the ADC in the Channel Enable Register
	ADC_CHER = ADC_EN_CH0;
}


void uart1_init()
{
	// Structure needed by Atmel Studio to map UART1 to the standard input and output
	const usart_serial_options_t uart_serial_options = {
		.baudrate = 115200,
		.paritytype = UART_MR_NOPARITY,
	};

	// Send a clock signal to this UART module
	pmc_enable_periph_clk(ID_UART1);

	// Initialize the Standard I/O UART to UART 1 at 115200, 8, N, 1
	stdio_serial_init(UART1, &uart_serial_options);
}

void uart0_init() {
	
	// Send a clock signal to this UART module
	pmc_enable_periph_clk(ID_UART0);
	// Set the baud rate to 9600 as per the formula provided.
	UART0_BRGR = ((120000000/9600)/16);  // 120 MHz / (16*9600)
	// Set the mode to no parity.
	UART0_MR = UART_MR_NOPARITY;
	// Enable the UART1 receiver and transmitter.
	UART0_CR = UART_CR_RXEN | UART_CR_TXEN;
}

void delay_ms(unsigned short delay_time){
	//Declare variables
	unsigned short x;
	
	// Outer while loop
	while (delay_time != 0x00)
	{
		// Inner for loop to wait for 1 ms
		for(x=0; x<9224; x++){
			// do nothing
		}
		// Decrement delay time
		delay_time--;
	}
}

void delay_us(unsigned short delay_time){
	//Declare variables
	unsigned short x;
	
	// Outer while loop
	while (delay_time != 0x00)
	{
		// Inner for loop to wait for 1 ms
		for(x=0; x<9; x++)
		{
			// do nothing
		}
		// Decrement delay time
		delay_time--;
	}
}

void PutCharacter (unsigned char ch){
	// Declare variable
	unsigned int status;
	
	// Read the UART0 status register
	status = UART0_SR;
	
	// Mask out all but the TxRDY bit
	status = status & UART_SR_TXRDY;
	
	// is the TxRDY bit set? If not, re-read & re-mask
	while(status == 0x00){
		//Re-read
		status = UART0_SR;
		//Re-mask
		status = status & UART_SR_TXRDY;
	}
	// Write the character to the transmitter holding register
	UART0_THR = ch;
}

unsigned char GetCharacter(){
	// Declare variable
	unsigned int status;
	unsigned char ch;
	
	//cRead the UART0 Status register
	status = UART0_SR;
	// Mask out the receiver Ready bit
	status = status & UART_SR_RXRDY;
	// Is the RXRDY bit set? If not, then re-read and re-mask
	while (status == 0x00){
		//cRe-read the UART1 Status Register
		status = UART0_SR;
		// Re-mask out the RXRDY bit
		status = status & UART_SR_RXRDY;
	}
	// The RXRDY bit is set, so read the character one the Receiver line
	// by reading it from the Receiver Holding Register (RHR)
	ch = UART0_RHR;
	// return this value
	return ch;
}

void PutString(unsigned char string[])
{
	// Declare variables
	unsigned char index;
	unsigned char ch;

	
	// Initialize index to 0
	index = 0;
	// Keep sending characters to PutCharacter until the Null character is found
	
	ch = string[index];
	
	while (ch!= 0x00)
	{
		PutCharacter(ch);
		index++;
		ch = string[index];
	}
}

void spi_init() {
	
	// Assign a clock signal to this peripheral
	pmc_enable_periph_clk(ID_SPI);

	// Configure for Master mode through the Mode Register
	SPI_MR = SPI_MR_MSTR;
	// Next configure the SPI serial clock baud rate (SCBR) for 1 MHz (120 MHz / 120)
	SPI_CSR0 = SPI_CSR_NCPHA + 0x7800;
	// Last enable the SPI module through the Control Register
	SPI_CR = SPI_CR_SPIEN;

	// Set Slave Select line high on Port C, bit 19
	PORTC_PIO_SODR = 0x00080000;
}

void spi_joystick_exchange() {

	// Declare variables
	unsigned char x_low, x_high, y_low, y_high;
	
	// Set the CS line low for the joystick
	PORTC_PIO_CODR = 0x00080000;

	// Delay 15 us as per the manual
	delay_us(15);
	
	// Send the first byte to turn the green LED on
	SPI_TDR = 0x81;

	// Wait for the Receive Data Ready Flag to be set
	while ((SPI_SR & SPI_SR_RDRF) == 0x00) {
		// wait until RDRF is set
	}
	// The first received byte is the low part of the x-axis value
	x_low = SPI_RDR;
	
	// Delay 10 us as per the manual
	delay_us(10);

	// Send the second byte, which is ignored by the joystick (dummy byte)
	SPI_TDR = 0x11;

	// Wait for the Receive Data Ready Flag to be set
	while ((SPI_SR & SPI_SR_RDRF) == 0x00) {
		// wait until RDRF is set
	}
	// The second received byte is the high part of the x-axis value
	x_high = SPI_RDR;

	// Delay 10 us as per the manual
	delay_us(10);

	// Send the third byte, which is ignored by the joystick (dummy byte)
	SPI_TDR = 0x22;

	// Wait for the Receive Data Ready Flag to be set
	while ((SPI_SR & SPI_SR_RDRF) == 0x00) {
		// wait until RDRF is set
	}
	// The third received byte is the low part of the y-axis value
	y_low = SPI_RDR;

	// Delay 10 us as per the manual
	delay_us(10);

	// Send the fourth byte, which is ignored by the joystick (dummy byte)
	SPI_TDR = 0x44;
	// Wait for the Receive Data Ready Flag to be set
	while ((SPI_SR & SPI_SR_RDRF) == 0x00) {
		// wait until RDRF is set
	}
	// The fourth received byte is the high part of the y-axis value
	y_high = SPI_RDR;

	// Delay 10 us as per the manual
	delay_us(10);

	// Send the fifth byte, which is ignored by the joystick (dummy byte)
	SPI_TDR = 0x88;
	// Wait for the Receive Data Ready Flag to be set
	while ((SPI_SR & SPI_SR_RDRF) == 0x00) {
		// wait until RDRF is set
	}
	// The fifth received byte holds the status of the two buttons on the joystick
	buttons = SPI_RDR;

	// Now that we are done, take the CS line back high
	PORTC_PIO_SODR = 0x00080000;
	
	// Convert the x and y low and high values to single values along each axis
	x_position = x_high * 0x100 + x_low;
	y_position= y_high * 0x100 + y_low;
}



void gpio_init(void) {
	// Give clocks to I/O ports A/B/C
	pmc_enable_periph_clk(ID_PIOA);
	pmc_enable_periph_clk(ID_PIOB);
	pmc_enable_periph_clk(ID_PIOC);
	
	// We want to configure Port C, bits 24-27 as inputs
	// 0000 1111 0000 0000 0000 0000 0000 0000
	//     0F        00        00        00
	// We want to configure Port C, bits 19-23 as outputs
	// 0000 0000 1111 1000 0000 0000 0000 0000
	//     00        78        00        00

	// So enable all 8 of these bits in the Port C Pin Enable Register
	PORTC_PIO_PER = 0x0FF80000;
	// Configure bits 19-22 as outputs in the Port C Output Enable Register
	PORTC_PIO_OER = 0x00F80000;
	// Configure bits 24-27 as inputs in the Port C Output Disable Register
	PORTC_PIO_ODR = 0x0F000000;

	// We want to configure Port A, bits 9-10 for Peripheral A functionality (UART0)
	// 0000 0000 0000 0000 0000 0110 0000 0000
	//     00        00        06        00
	
	// We want to configure Port A, bits 12-14 for Peripheral A functionality (SPI)
	// 0000 0000 0000 0000 0111 0000 0000 0000
	//     00        00        70        00
	
	// We want to configure Port A, bit 19 for Peripheral B functionality (PWM)
	// 0000 0000 0000 1000 0000 0000 0000 0000
	//     00        08        00        00

	// So disable these 6 bits in the Port A Pin Disable Register
	PORTA_PIO_PDR = 0x00087600;

	// And assign them to Peripheral A functionality by writing 00 to both of the Port A Peripheral Select Registers
	// and Peripheral B functionality by writing 1 to ABCDSR1 and 0 to ABCDSR2.
	PORTA_PIO_ABCDSR1 = 0x00080000;
	PORTA_PIO_ABCDSR2 = 0x00000000;
	
	// Configure Port C, bit 24 to generate an interrupt on a rising edge
	PORTC_PIO_IER = 0x01000000;			// Enable bit 24 for interrupts
	PORTC_PIO_AIMER = 0x01000000;		// Set bit 24 for additional information
	PORTC_PIO_REHLSR = 0x01000000;		// Set bit 24 for rising edge
	
	// Enable Port C interrupts
	NVIC_EnableIRQ(PIOC_IRQn);
	
}



