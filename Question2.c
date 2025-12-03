#include <stdio.h>
void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets);
int main(){
    calculateFuel(50,20,10,5,0,8);
    return 0;
}

void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
    //base case
    if ((planet == totalPlanets) || (fuel <= 0))
    {
        printf("Journey Halted\n");
        return;
    }
    else{
        if (planet > 0)
        {
            fuel -= consumption;
            if (planet%3 == 0) fuel += recharge; //assuming 
            if (planet%4 == 0) fuel += solarBonus;
            printf("After Crossing Planet %d Remaining Fuel = %d ",planet,fuel);
        }
        if (fuel <= 0)
        {
            printf("and it can not travel further\n");
        }
        else{
            printf("and it can travel further\n");
        }
        calculateFuel(fuel,consumption,recharge,solarBonus,planet+1,totalPlanets);
    }
    
}