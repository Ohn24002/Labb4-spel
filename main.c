#include "Labb4.h"


int main (void)  
{  
    uarte_rtc_error(); //Initierar uarte och rtc
    leds_stuff(); //Fixar alla leds
    nrfx_systick_init(); //Initierar systik
    
    nrf_gpio_cfg_input(BUTTON1, NRF_GPIO_PIN_PULLUP);

    int choice = 0;
    char msg[] ="\n\rPress button 1. Start game.";

    do//Loopar så man kan fortsätta spela
    {
        uarte_write(msg, strlen(msg));

        //Loop väntar på knapptryck
        do
        {
            if(nrf_gpio_pin_read(BUTTON1) == 0)
            {
                choice = 1; 
                break;
            } 

        }while(nrf_gpio_pin_read(BUTTON1) != 0);

        //Sätter nytt seed till srand
        int time = nrfx_rtc_counter_get(&rtc_instance2);
        srand(time);

        //Startar Game
        switch(choice)
        {
            case 1: start_game_grupp31();
                    break;

            default:
                    break;
        }
    }while(1);
}
