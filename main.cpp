#include "helpers.h"
#define ROAD_FILE "roads.txt"
#define LOCATIONS_FILE "locations.txt"

//Author: David Lawrence

int main(){
    cityGraph city;
    EmergencyHeap dispatchQueue;
    loadFile(city, LOCATIONS_FILE, ROAD_FILE);
    int choice = -1;

    while(choice != 0){
        displayMenu(choice);
        switch (choice){
            case 1:
                choice1(dispatchQueue);
                break;
            case 2: 
                choice2(dispatchQueue);
                break;
            case 3:
                choice3(dispatchQueue, city);
                break;
            case 4: 
                choice4(dispatchQueue);
                break;
            case 5:
                choice5(city);
                break;
            case 6:
                choice6(city);
                break;
            case 7:
                choice7(city);
                break;
            case 8:
                city.display();
                break;
            case 9:
                choice9(city);
                break;
            case 10:
                choice10(city);
                break;
            default:
                choice = 0;
        }
    }
    return 0;
}