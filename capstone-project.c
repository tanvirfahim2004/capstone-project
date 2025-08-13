#include <stdio.h>
#include <string.h>

struct student {
    char name[100], phone[100], email[100], id[20], room[20];
};

void registration() {
    FILE *file;
    file = fopen("hostel.txt", "a");
    if (file == NULL) {
        printf("File does not exist.\n");
    } else {
        struct student s;
        fflush(stdin);
        printf("Enter Name : ");
        fgets(s.name, sizeof(s.name), stdin);

        printf("Enter Phone : ");
        fgets(s.phone, sizeof(s.phone), stdin);

        printf("Enter Email : ");
        fgets(s.email, sizeof(s.email), stdin);

        printf("Enter ID : ");
        fgets(s.id, sizeof(s.id), stdin);

        printf("Enter Room No : ");
        fgets(s.room, sizeof(s.room), stdin);

       
        fprintf(file, "%s", s.name);
        fprintf(file, "%s", s.phone);
        fprintf(file, "%s", s.email);
        fprintf(file, "%s", s.id);
        fprintf(file, "%s", s.room);

        fclose(file);
        printf("Student registered successfully in hostel system.\n");
    }
}
void searchStudent() {
    struct student s;
    char searchTerm[100];
    int found = 0;

    FILE *file;
    file = fopen("hostel.txt", "r");
    if (file == NULL) {
        printf("File does not exist.\n");
    } else {
        fflush(stdin);
        printf("Enter Name or ID to search: ");
        fgets(searchTerm, sizeof(searchTerm), stdin);

        
        searchTerm[strcspn(searchTerm, "\n")] = '\0';

        while (fgets(s.name, sizeof(s.name), file) &&
               fgets(s.phone, sizeof(s.phone), file) &&
               fgets(s.email, sizeof(s.email), file) &&
               fgets(s.id, sizeof(s.id), file) &&
               fgets(s.room, sizeof(s.room), file)) {

           
            s.name[strcspn(s.name, "\n")] = '\0';
            s.id[strcspn(s.id, "\n")] = '\0';

            if (strcmp(s.name, searchTerm) == 0 || strcmp(s.id, searchTerm) == 0) {
                printf("\nStudent Found:\n");
                printf("Name : %s\nPhone : %sEmail : %sID : %sRoom No : %s\n",
                       s.name, s.phone, s.email, s.id, s.room);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("Student not found.\n");
        }

        fclose(file);
    }
}

void displayStudents() {
    struct student s;
    FILE *file;
    file = fopen("hostel.txt", "r");
    if (file == NULL) {
        printf("File does not exist.\n");
    } else {
        printf("\n--- Hostel Students List ---\n");

        while (fgets(s.name, sizeof(s.name), file) &&
               fgets(s.phone, sizeof(s.phone), file) &&
               fgets(s.email, sizeof(s.email), file) &&
               fgets(s.id, sizeof(s.id), file) &&
               fgets(s.room, sizeof(s.room), file)) {
            printf("Name : %sPhone : %sEmail : %sID : %sRoom No : %s\n",
                   s.name, s.phone, s.email, s.id, s.room);
        }

        fclose(file);
    }
}
void seatAvailability() {
    struct student s;
    char checkRoom[20];
    int taken = 0;

    FILE *file;
    file = fopen("hostel.txt", "r");
    if (file == NULL) {
        printf("File does not exist.\n");
    } else {
        fflush(stdin);
        printf("Enter Room No to check: ");
        fgets(checkRoom, sizeof(checkRoom), stdin);

        while (fgets(s.name, sizeof(s.name), file) &&
               fgets(s.phone, sizeof(s.phone), file) &&
               fgets(s.email, sizeof(s.email), file) &&
               fgets(s.id, sizeof(s.id), file) &&
               fgets(s.room, sizeof(s.room), file)) {

            if (strstr(s.room, checkRoom) != NULL) {
                taken = 1;
                printf("Room %s is already allocated to %s\n", s.room, s.name);
                break;
            }
        }

        if (!taken) {
            printf("Room %s is available.\n", checkRoom);
        }

        fclose(file);
    }
}

void updateSeatInfo() {
    struct student s;
    char searchID[20];
    int found = 0;

    FILE *file, *temp;
    file = fopen("hostel.txt", "r");
    temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL) {
        printf("Error opening file.\n");
    } else {
        fflush(stdin);
        printf("Enter Student ID to update room: ");
        fgets(searchID, sizeof(searchID), stdin);

        while (fgets(s.name, sizeof(s.name), file) &&
               fgets(s.phone, sizeof(s.phone), file) &&
               fgets(s.email, sizeof(s.email), file) &&
               fgets(s.id, sizeof(s.id), file) &&
               fgets(s.room, sizeof(s.room), file)) {

            if (strstr(s.id, searchID) != NULL) {
                printf("Current Room: %s", s.room);
                printf("Enter New Room No: ");
                fgets(s.room, sizeof(s.room), stdin);
                found = 1;
            }

           
            fprintf(temp, "%s", s.name);
            fprintf(temp, "%s", s.phone);
            fprintf(temp, "%s", s.email);
            fprintf(temp, "%s", s.id);
            fprintf(temp, "%s", s.room);
        }

        fclose(file);
        fclose(temp);

       
        remove("hostel.txt");
        rename("temp.txt", "hostel.txt");

        if (found) {
            printf("Room updated successfully.\n");
        } else {
            printf("Student ID not found.\n");
        }
    }
}

void deleteStudent() {
    struct student s;
    char searchID[20];
    int found = 0;

    FILE *file, *temp;
    file = fopen("hostel.txt", "r");
    temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL) {
        printf("Error opening file.\n");
    } else {
        fflush(stdin);
        printf("Enter Student ID to delete: ");
        fgets(searchID, sizeof(searchID), stdin);

        while (fgets(s.name, sizeof(s.name), file) &&
               fgets(s.phone, sizeof(s.phone), file) &&
               fgets(s.email, sizeof(s.email), file) &&
               fgets(s.id, sizeof(s.id), file) &&
               fgets(s.room, sizeof(s.room), file)) {

            if (strstr(s.id, searchID) != NULL) {
                found = 1; 
                printf("Record for ID %s deleted.\n", searchID);
                continue;
            }

           
            fprintf(temp, "%s", s.name);
            fprintf(temp, "%s", s.phone);
            fprintf(temp, "%s", s.email);
            fprintf(temp, "%s", s.id);
            fprintf(temp, "%s", s.room);
        }

        fclose(file);
        fclose(temp);

       
        remove("hostel.txt");
        rename("temp.txt", "hostel.txt");

        if (!found) {
            printf("Student ID not found.\n");
        }
    }
}
struct fee {
    char id[20], name[100], amount[20], date[20];
};

void feePayment() {
    struct fee f;
    FILE *file;
    file = fopen("fees.txt", "a");
    if (file == NULL) {
        printf("File does not exist.\n");
    } else {
        fflush(stdin);
        printf("Enter Student ID: ");
        fgets(f.id, sizeof(f.id), stdin);

        printf("Enter Name: ");
        fgets(f.name, sizeof(f.name), stdin);

        printf("Enter Amount want to paid: ");
        fgets(f.amount, sizeof(f.amount), stdin);

        printf("Enter Payment Date: ");
        fgets(f.date, sizeof(f.date), stdin);

        fprintf(file, "%s", f.id);
        fprintf(file, "%s", f.name);
        fprintf(file, "%s", f.amount);
        fprintf(file, "%s", f.date);

        fclose(file);
         printf("\n- - - - - - - - - - - - - - - -\n");
    printf("      Payment Successful!          \n");
    printf("  Thank you for your payment.        \n");
    printf("- - - - - - - - - - - - - - - - - - - -\n\n");
    }
}

void displayPayments() {
    struct fee f;
    FILE *file = fopen("fees.txt", "r");
    if (file == NULL) {
        printf("No payment records found.\n");
        return;
    }

    printf("\n- - - Payment Records - - -\n");
    printf("%-20s %-30s %-10s %-15s\n", "Student ID", "Name", "Amount", "Date");
    printf("- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - \n");

    while (fgets(f.id, sizeof(f.id), file) != NULL &&
           fgets(f.name, sizeof(f.name), file) != NULL &&
           fgets(f.amount, sizeof(f.amount), file) != NULL &&
           fgets(f.date, sizeof(f.date), file) != NULL) {

        f.id[strcspn(f.id, "\n")] = '\0';
        f.name[strcspn(f.name, "\n")] = '\0';
        f.amount[strcspn(f.amount, "\n")] = '\0';
        f.date[strcspn(f.date, "\n")] = '\0';

        printf("%-20s %-30s %-10s %-15s\n", f.id, f.name, f.amount, f.date);
    }

    fclose(file);
}

void sendMessageToStudent() {
    char studentID[20];
    char message[256];
    struct student s;
    int found = 0;

    printf("Enter Student ID to send message: ");
    fflush(stdin);
    fgets(studentID, sizeof(studentID), stdin);
    studentID[strcspn(studentID, "\n")] = '\0';

    FILE *file = fopen("hostel.txt", "r");
    if (file == NULL) {
        printf("Students file not found.\n");
        return;
    }

    while (fgets(s.name, sizeof(s.name), file) &&
           fgets(s.phone, sizeof(s.phone), file) &&
           fgets(s.email, sizeof(s.email), file) &&
           fgets(s.id, sizeof(s.id), file) &&
           fgets(s.room, sizeof(s.room), file)) {

        s.id[strcspn(s.id, "\n")] = '\0';

        if (strcmp(s.id, studentID) == 0) {
            found = 1;
            break;
        }
    }
    fclose(file);

    if (!found) {
        printf("Student ID %s not found.\n", studentID);
        return;
    }

    printf("Enter your message: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0'; 

   
    char filename[50];
    snprintf(filename, sizeof(filename), "%s_msg.txt", studentID);

    FILE *msgFile = fopen(filename, "a");
    if (msgFile == NULL) {
        printf("Failed to open message file.\n");
        return;
    }

    fprintf(msgFile, "To: %s\nMessage: %s\n- - -\n", s.name, message);
    fclose(msgFile);

    printf("Message saved to %s\n", filename);
}



int main() {
    int choice;

    do {
        printf("\nHostel Management System\n");
        printf("1. Registration\n");
        printf("2. Search Student\n");
        printf("3. Display All Students\n");
        printf("4. Seat Availability\n");
        printf("5. Update Seat Info\n");
        printf("6. Delete Student\n");
        printf("7. Fee Payment\n");
        printf("8. Display Payment Records\n");
        printf("9. sendMessageToStudent\n");
        printf("10. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                registration();
                break;
            case 2:
                searchStudent();
                break;
            case 3:
                displayStudents();
                break;
            case 4:
                seatAvailability();
                break;
            case 5:
                updateSeatInfo();
                break;
            case 6:
                deleteStudent();
                break;
            case 7:
                feePayment();
                break;
            case 8:
                displayPayments();
                break;
            case 9:
                sendMessageToStudent();
                break;
            case 10:
                printf("Exiting Hostel Management System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 10);

    return 0;
}


