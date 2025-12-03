#include <stdio.h>

int simulateFuel(int fuel, int use, int gravGain, int solarGain, int current, int total) {

    if (fuel <= 0) {
        printf("Fuel depleted\n");
        return 0;
    }

    if (current > total) {
        printf("Journey completed\n");
        return 1;
    }

    fuel -= use;                 
    fuel += gravGain;         

    if (current % 4 == 0) {      
        fuel += solarGain;
    }

    if (fuel < 0) fuel = 0;      

    printf("Planet %d: Fuel Remaining = %d\n", current, fuel);
    return simulateFuel(fuel, use, gravGain, solarGain, current + 1, total);
}

int main() {

    int fuel, use, gravGain, solarGain, total;

    printf("Initial Fuel: ");
    scanf("%d", &fuel);

    printf("Fuel Consumption per Planet: ");
    scanf("%d", &use);

    printf("Fuel Regenerated in Grav Zones: ");
    scanf("%d", &gravGain);

    printf("Solar Recharge Bonus: ");
    scanf("%d", &solarGain);

    printf("Total Planets to Visit: ");
    scanf("%d", &total);

    int success = simulateFuel(fuel, use, gravGain, solarGain, 1, total);

    if (success)
        printf("Mission Successful!\n");
    else
        printf("Mission Failed!\n");

    return 0;
}