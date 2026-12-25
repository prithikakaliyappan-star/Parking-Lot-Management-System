
#include <stdio.h>
#include <string.h>

#define TOTAL_SLOTS 10

typedef enum {
    CAR = 1,
    BIKE = 2
} VehicleType;

typedef struct {
    int slotNumber;
    char vehicleNumber[20];
    VehicleType type;
    int occupied;
} ParkingSlot;

ParkingSlot slots[TOTAL_SLOTS];

void initializeSlots() {
    for (int i = 0; i < TOTAL_SLOTS; i++) {
        slots[i].slotNumber = i + 1;
        slots[i].occupied = 0;
    }
}

void parkVehicle() {
    int type, found = -1;
    char number[20];

    printf("\nEnter vehicle number: ");
    scanf("%19s", number);

    printf("1. Car\n2. Bike\nChoose vehicle type: ");
    scanf("%d", &type);

    if (type != CAR && type != BIKE) {
        printf("Invalid vehicle type!\n");
        return;
    }

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (!slots[i].occupied) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Parking lot is full!\n");
        return;
    }

    slots[found].occupied = 1;
    slots[found].type = (VehicleType)type;
    strcpy(slots[found].vehicleNumber, number);

    printf("Vehicle parked successfully!\n");
    printf("Allocated Slot: %d\n", slots[found].slotNumber);
}

void displaySlots() {
    printf("\n--- PARKING SLOT DETAILS ---\n");

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        printf("Slot %d: ", slots[i].slotNumber);

        if (slots[i].occupied) {
            printf("Occupied - %s (%s)\n",
                   slots[i].vehicleNumber,
                   slots[i].type == CAR ? "Car" : "Bike");
        } else {
            printf("Available\n");
        }
    }
}

void removeVehicle() {
    char number[20];
    int found = 0, fee;

    printf("\nEnter vehicle number to remove: ");
    scanf("%19s", number);

    for (int i = 0; i < TOTAL_SLOTS; i++) {
        if (slots[i].occupied &&
            strcmp(slots[i].vehicleNumber, number) == 0) {

            fee = slots[i].type == CAR ? 50 : 20;

            printf("Vehicle removed successfully!\n");
            printf("Parking Fee: Rs.%d\n", fee);

            slots[i].occupied = 0;
            slots[i].vehicleNumber[0] = '\0';

            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Vehicle not found!\n");
    }
}

int main() {
    int choice;

    initializeSlots();

    do {
        printf("\n===== PARKING LOT MANAGEMENT SYSTEM =====\n");
        printf("1. Park Vehicle\n");
        printf("2. Display Parking Slots\n");
        printf("3. Remove Vehicle and Calculate Fee\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                parkVehicle();
                break;

            case 2:
                displaySlots();
                break;

            case 3:
                removeVehicle();
                break;

            case 4:
                printf("Thank you for using Parking System!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
