#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void enterLaunchParameters();
void simulateTrajectory();
void saveTrajectoryData();

int main() {
	
    int choice;
    
    do{
    	
        printf("\nWelcome to the Rocket Launch Simulator!\n");
        printf("---------------------------------------\n");
        printf("1. Enter launch parameters\n");
        printf("2. Simulate rocket trajectory\n");
        printf("3. Save trajectory data\n");
        printf("4. Exit\n");
        
        while(1) {
        	printf("Choice:");
        	if (scanf("%d",&choice) !=1 || choice<1 || choice>4) {
        		printf("Invalid input! Please enter a number between 1 and 4.\n");
        		while(getchar()!='\n');
			}
			else {
				while (getchar()!='\n');
				break;
			}
		}
		
        switch (choice) {
            case 1:
                enterLaunchParameters();
                break;
            case 2:
                simulateTrajectory(); 
                break;
            case 3: {
                FILE *trajectoryFile = fopen("trajectory.txt", "w");
                if (trajectoryFile == NULL) {
                    printf("Error: Unable to open trajectory.txt for writing!\n");
                    break;
                }
                saveTrajectoryData(trajectoryFile); 
                fclose(trajectoryFile);
                printf("Graph saved to trajectory.txt!\n");
                break;
            }
            case 4:
                printf("Exiting the program!\n");
                break;
        	
        }
    }
	while(choice!=4);

    return 0;
}

void enterLaunchParameters() {
    FILE *file = fopen("rocket_data.txt", "w");
    if (file == NULL) {
        printf("Error: Unable to open rocket_data.txt!\n");
        return;
    }

    double initialVelocity, gravity, launchHeight;

	while(1) {
	printf("\nEnter initial velocity (m/s): ");
    
	if(scanf("%lf", &initialVelocity) != 1 || initialVelocity < 0) {
    	printf("Invalid input! Please enter a positive number.\n");
    	while (getchar()!='\n');
    }
    else {
    	while (getchar()!='\n');
    	break;
	}
}

	while(1) {
	
    printf("Enter gravity (m/s^2, default 9.8): ");
    if(scanf("%lf", &gravity) != 1 || gravity <=0) {
    	printf("Invalid input! Gravity must be a positive number.\n");
    	while (getchar()!='\n');
	}
	else {
		while (getchar()!='\n');
		break;
	}
}

	while(1) {
	
    printf("Enter launch height (m): ");
    if(scanf("%lf", &launchHeight) != 1 || launchHeight < 0) {
  		printf("Invalid input! Please enter a non-negative number.\n");
		while (getchar()!='\n');    	
	}
	else {
		while (getchar()!='\n');
		break;
	}
}

    fprintf(file, "%lf %lf %lf", initialVelocity, gravity, launchHeight);
    fclose(file);
    printf("Rocket parameters saved to rocket_data.txt!\n");
}

void simulateTrajectory() { 
    FILE *file = fopen("rocket_data.txt", "r");
    if (file == NULL) {
        printf("Error: No saved parameters found. Please enter launch parameters first.\n");
        return;
    }

    double velocity, gravity, initialHeight, height, maxHeight, timeToPeak, totalFlightTime;
    int i, j;

    fscanf(file, "%lf %lf %lf", &velocity, &gravity, &initialHeight);
    fclose(file);

    timeToPeak = velocity / gravity;
    totalFlightTime = (velocity + sqrt(velocity * velocity + 2 * gravity * initialHeight)) / gravity;
    maxHeight = (velocity * velocity) / (2 * gravity) + initialHeight;

    int graphHeight = (int)(maxHeight / 5); 
    printf("\nReading rocket parameters from file...\n");
    printf("Equation: height(t) = -%.2f * t^2 + %.2f * t + %.2f\n", gravity / 2, velocity, initialHeight);
    printf("Simulating trajectory...\n\n");

    for (i = graphHeight; i > 0; i--) {
        double currentHeight = i * 5; 
        printf("%6.1f |", currentHeight);

        for (j = 0; j <= (int)totalFlightTime; j++) { 
            if (j <= (int)timeToPeak) {
                height = velocity * j - (0.5 * gravity * j * j) + initialHeight;
                if ((int)(height / 5) == i) {
                    printf(" # ");
                } else {
                    printf("   ");
                }
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }

    printf("       ");
    for (i = 0; i <= (int)totalFlightTime; i++) {
        printf("--|");
    }
    printf("\n");

    printf("       ");
    for (i = 0; i <= (int)totalFlightTime; i++) {
        printf("%3d", i);
    }
    printf("\n");
}

void saveTrajectoryData(FILE *outputFile) {
    FILE *file = fopen("rocket_data.txt", "r");
    if (file == NULL) {
        fprintf(outputFile, "Error: No saved parameters found.\n");
        return;
    }

    double velocity, gravity, initialHeight, height, maxHeight, timeToPeak, totalFlightTime;
    int i, j;

    fscanf(file, "%lf %lf %lf", &velocity, &gravity, &initialHeight);
    fclose(file);

    timeToPeak = velocity / gravity;
    totalFlightTime = (velocity + sqrt(velocity * velocity + 2 * gravity * initialHeight)) / gravity;
    maxHeight = (velocity * velocity) / (2 * gravity) + initialHeight;
	printf("\nMaximum altitude: %.2lf meters\n",maxHeight);
	printf("Total flight duration: %.2lf seconds\n",totalFlightTime);

    int graphHeight = (int)(maxHeight / 5); 
    fprintf(outputFile, "Equation: height(t) = -%.2f * t^2 + %.2f * t + %.2f\n", gravity / 2, velocity, initialHeight);
    fprintf(outputFile, "Simulating trajectory...\n\n");

    for (i = graphHeight; i > 0; i--) {
        double currentHeight = i * 5; 
        fprintf(outputFile, "%6.1f |", currentHeight);

        for (j = 0; j <= (int)totalFlightTime; j++) { 
            if (j <= (int)timeToPeak) {
                height = velocity * j - (0.5 * gravity * j * j) + initialHeight;
                if ((int)(height / 5) == i) {
                    fprintf(outputFile, " # ");
                } else {
                    fprintf(outputFile, "   ");
                }
            } else {
                fprintf(outputFile, "   ");
            }
        }
        fprintf(outputFile, "\n");
    }

    fprintf(outputFile, "       ");
    for (i = 0; i <= (int)totalFlightTime; i++) {
        fprintf(outputFile, "--|");
    }
    fprintf(outputFile, "\n");

    fprintf(outputFile, "       ");
    for (i = 0; i <= (int)totalFlightTime; i++) {
        fprintf(outputFile, "%3d", i);
    }
    fprintf(outputFile, "\n");

    fprintf(outputFile, "\nMaximum altitude: %.2lf meters\n", maxHeight);
    fprintf(outputFile, "Total flight duration: %.2lf seconds\n", totalFlightTime);
}
