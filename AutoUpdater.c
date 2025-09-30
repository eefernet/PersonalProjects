//
// Created by Ethan Jamieson on 9/27/25.
//

#include <stdio.h>   // For printf
#include <stdlib.h>  // For system()
#include <unistd.h>  // For sleep() if needed
#include <time.h>    // For logging timestamps (optional)
#include <c++/v1/cstring>

int main() {

    FILE *fp;
    char buffer[256];
    int upgradable_count = 0;

    time_t now = time(NULL);
    printf("Auto updater starting: %s", ctime(&now));

    // Run command and capture output
    fp = popen("sudo apt list --upgradable 2>/dev/null", "r");
    if (fp == NULL) {
        perror("popen failed");
        return 1;
    }

    // Read output line by line
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        // Skip the first line ("Listing...")
        if (strstr(buffer, "Listing...") != NULL) {
            continue;
        }
        // Print each upgradable package (optional)
        printf("Upgradable package: %s", buffer);
        upgradable_count++;
    }

    // Close the pipe
    int status = pclose(fp);
    if (status == -1) {
        perror("pclose failed");
        return 1;
    }
    // Check if there are upgradable packages
    if (upgradable_count > 0) {
        printf("Found %d upgradable package(s).\n", upgradable_count);
        printf("...Updating system please wait...");
        int updateResult = system("sudo apt-get upgrade -y");

        if(updateResult != 0) {
            printf("Error trying to update, make sure program is running sudo\n");
            return 1;
        }
        printf("...Removing old packages, cleaning...");
        system("sudo apt autoremove -y");
        printf("Successfully updated and removed old packages. Finished at %s", ctime(&now));

    } else {
        printf("No packages to upgrade.\n");
    }
    return 0;
}
