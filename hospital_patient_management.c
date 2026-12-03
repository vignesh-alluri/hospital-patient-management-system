#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef union {
    char receipt[20];
    char card[5];
    char insurance[40];
} Payment;

typedef struct {
    int id, age, mode;
    char name[50], gender[15];
    char disease[60], doctor[50];
    float bill;
    Payment payment;
} Patient;

const char *fileName = "patients.dat";

void inputPatient(Patient *p) {
    printf("Patient ID: "); scanf("%d", &p->id);
    printf("Name: "); scanf(" %49[^\n]", p->name);
    printf("Age: "); scanf("%d", &p->age);
    printf("Gender: "); scanf(" %14[^\n]", p->gender);
    printf("Disease / reason: "); scanf(" %59[^\n]", p->disease);
    printf("Doctor: "); scanf(" %49[^\n]", p->doctor);
    printf("Bill amount (Rs.): "); scanf("%f", &p->bill);
    printf("Payment (1-Cash, 2-Card, 3-Insurance): ");
    scanf("%d", &p->mode);
    if (p->mode == 1) {
        printf("Receipt number: "); scanf(" %19s", p->payment.receipt);
    } else if (p->mode == 2) {
        printf("Card digits: "); scanf(" %4s", p->payment.card);
    } else {
        p->mode = 3;
        printf("Insurance provider: ");
        scanf(" %39[^\n]", p->payment.insurance);
    }
}

int exists(int id) {
    Patient p;
    FILE *fp = fopen(fileName, "rb");
    if (!fp) return 0;
    while (fread(&p, sizeof(p), 1, fp))
        if (p.id == id) { fclose(fp); return 1; }
    fclose(fp);
    return 0;
}

void addPatient(void) {
    Patient p;
    inputPatient(&p);
    if (exists(p.id)) { printf("ID already exists.\n"); return; }
    FILE *fp = fopen(fileName, "ab");
    if (!fp) { printf("File error.\n"); return; }
    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);
    printf("Patient saved.\n");
}

void showPatient(Patient p) {
    printf("\nID: %d\nName: %s\nAge: %d\nGender: %s\n", p.id, p.name, p.age, p.gender);
    printf("Disease: %s\nDoctor: %s\nBill: Rs. %.2f\n", p.disease, p.doctor, p.bill);
    printf("Payment: ");
    if (p.mode == 1) printf("Cash (%s)\n", p.payment.receipt);
    else if (p.mode == 2) printf("Card (%s)\n", p.payment.card);
    else printf("Insurance (%s)\n", p.payment.insurance);
}

void displayPatients(void) {
    Patient p;
    FILE *fp = fopen(fileName, "rb");
    if (!fp) { printf("No records found.\n"); return; }
    while (fread(&p, sizeof(p), 1, fp)) showPatient(p);
    fclose(fp);
}

void searchPatient(void) {
    Patient p;
    int id, found = 0;
    printf("Enter patient ID: "); scanf("%d", &id);
    FILE *fp = fopen(fileName, "rb");
    if (!fp) { printf("No records found.\n"); return; }
    while (fread(&p, sizeof(p), 1, fp))
        if (p.id == id) { showPatient(p); found = 1; break; }
    fclose(fp);
    if (!found) printf("Patient not found.\n");
}

void updatePatient(void) {
    Patient p;
    int id, found = 0;
    printf("Enter patient ID to update: "); scanf("%d", &id);
    FILE *fp = fopen(fileName, "rb+");
    if (!fp) { printf("No records found.\n"); return; }
    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("Enter new details:\n");
            inputPatient(&p);
            fseek(fp, -(long)sizeof(p), SEEK_CUR);
            fwrite(&p, sizeof(p), 1, fp);
            found = 1;
            break;
        }
    }
    fclose(fp);
    printf(found ? "Patient updated.\n" : "Patient not found.\n");
}

void deletePatient(void) {
    Patient p;
    int id, found = 0;
    printf("Enter patient ID to delete: "); scanf("%d", &id);
    FILE *fp = fopen(fileName, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp || !temp) {
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        printf("File error.\n"); return;
    }
    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) found = 1;
        else fwrite(&p, sizeof(p), 1, temp);
    }
    fclose(fp); fclose(temp);
    if (found) {
        remove(fileName);
        rename("temp.dat", fileName);
        printf("Patient deleted.\n");
    } else {
        remove("temp.dat");
        printf("Patient not found.\n");
    }
}

void generateBill(void) {
    Patient p;
    int id, found = 0;
    printf("Enter patient ID: "); scanf("%d", &id);
    FILE *fp = fopen(fileName, "rb");
    if (!fp) { printf("No records found.\n"); return; }
    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id) {
            printf("\n===== Hospital Bill =====\nPatient Name: %s\n", p.name);
            printf("Consultation / Total: Rs. %.2f\n", p.bill);
            printf("Thank You!\n");
            found = 1; break;
        }
    }
    fclose(fp);
    if (!found) printf("Patient not found.\n");
}

int main(void) {
    int choice;
    do {
        printf("\n===== HOSPITAL PATIENT MANAGEMENT =====\n");
        printf("1. Add Patient\n2. Display All Patients\n3. Search Patient\n");
        printf("4. Update Patient\n5. Delete Patient\n6. Generate Bill\n0. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: addPatient(); break;
            case 2: displayPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: generateBill(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
