#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PATIENTS 100
#define MAX_NAME 50
#define MAX_DNA 100
#define FILE_NAME "patients.txt"

struct Patient {
    int id;
    char name[MAX_NAME];
    int age;
    char dna[MAX_DNA];
};

void addPatient(struct Patient patients[], int *count);
void viewAllPatients(struct Patient patients[], int count);
void searchPatientByID(struct Patient patients[], int count);
void searchPatientByName(struct Patient patients[], int count);
void analyzeDNA(char dna[]);
void compareDNA(struct Patient patients[], int count);
void searchPattern(struct Patient patients[], int count);
void rankByGCContent(struct Patient patients[], int count);
void savePatientsToFile(struct Patient patients[], int count);
void loadPatientsFromFile(struct Patient patients[], int *count);
void menu();

void analyzeDNA(char dna[]) {
    int countA = 0, countT = 0, countG = 0, countC = 0;
    int length = strlen(dna);
    
    for (int i = 0; i < length; i++) {
        switch(toupper(dna[i])) {
            case 'A': countA++; break;
            case 'T': countT++; break;
            case 'G': countG++; break;
            case 'C': countC++; break;
        }
    }
    
    double gcContent = ((double)(countG + countC) / length) * 100;
    
    printf("\n=== DNA Analysis ===\n");
    printf("Sequence: %s\n", dna);
    printf("Length: %d\n", length);
    printf("A count: %d\n", countA);
    printf("T count: %d\n", countT);
    printf("G count: %d\n", countG);
    printf("C count: %d\n", countC);
    printf("GC Content: %.2f%%\n", gcContent);
}

void addPatient(struct Patient patients[], int *count) {
    if (*count >= MAX_PATIENTS) {
        printf("Database is full!\n");
        return;
    }
    
    printf("\n=== Add New Patient ===\n");
    printf("Enter Patient ID: ");
    scanf("%d", &patients[*count].id);
    getchar();
    
    printf("Enter Patient Name: ");
    fgets(patients[*count].name, MAX_NAME, stdin);
    patients[*count].name[strcspn(patients[*count].name, "\n")] = 0;
    
    printf("Enter Patient Age: ");
    scanf("%d", &patients[*count].age);
    getchar();
    
    printf("Enter DNA Sequence (A, T, G, C only): ");
    fgets(patients[*count].dna, MAX_DNA, stdin);
    patients[*count].dna[strcspn(patients[*count].dna, "\n")] = 0;
    
    (*count)++;
    printf("Patient added successfully!\n");
}

void viewAllPatients(struct Patient patients[], int count) {
    if (count == 0) {
        printf("No patients in database!\n");
        return;
    }
    
    printf("\n=== All Patients ===\n");
    for (int i = 0; i < count; i++) {
        printf("\nPatient %d:\n", i + 1);
        printf("  ID: %d\n", patients[i].id);
        printf("  Name: %s\n", patients[i].name);
        printf("  Age: %d\n", patients[i].age);
        printf("  DNA: %s\n", patients[i].dna);
    }
}

void searchPatientByID(struct Patient patients[], int count) {
    printf("\n=== Search by ID ===\n");
    int searchID;
    printf("Enter Patient ID to search: ");
    scanf("%d", &searchID);
    
    for (int i = 0; i < count; i++) {
        if (patients[i].id == searchID) {
            printf("\nFound!\n");
            printf("Name: %s\n", patients[i].name);
            printf("Age: %d\n", patients[i].age);
            printf("DNA: %s\n", patients[i].dna);
            return;
        }
    }
    printf("Patient not found!\n");
}

void searchPatientByName(struct Patient patients[], int count) {
    printf("\n=== Search by Name ===\n");
    char searchName[MAX_NAME];
    getchar();
    printf("Enter Patient Name to search: ");
    fgets(searchName, MAX_NAME, stdin);
    searchName[strcspn(searchName, "\n")] = 0;
    
    for (int i = 0; i < count; i++) {
        if (strcmp(patients[i].name, searchName) == 0) {
            printf("\nFound!\n");
            printf("ID: %d\n", patients[i].id);
            printf("Age: %d\n", patients[i].age);
            printf("DNA: %s\n", patients[i].dna);
            return;
        }
    }
    printf("Patient not found!\n");
}

void compareDNA(struct Patient patients[], int count) {
    if (count < 2) {
        printf("Need at least 2 patients to compare!\n");
        return;
    }
    
    printf("\n=== Compare DNA ===\n");
    int id1, id2;
    printf("Enter first Patient ID: ");
    scanf("%d", &id1);
    printf("Enter second Patient ID: ");
    scanf("%d", &id2);
    
    int idx1 = -1, idx2 = -1;
    for (int i = 0; i < count; i++) {
        if (patients[i].id == id1) idx1 = i;
        if (patients[i].id == id2) idx2 = i;
    }
    
    if (idx1 == -1 || idx2 == -1) {
        printf("One or both patients not found!\n");
        return;
    }
    
    char *dna1 = patients[idx1].dna;
    char *dna2 = patients[idx2].dna;
    int len1 = strlen(dna1);
    int len2 = strlen(dna2);
    int minLen = len1 < len2 ? len1 : len2;
    int matches = 0;
    
    printf("\nPatient 1 (%s): %s\n", patients[idx1].name, dna1);
    printf("Patient 2 (%s): %s\n", patients[idx2].name, dna2);
    
    printf("\nComparison:\n");
    for (int i = 0; i < minLen; i++) {
        if (dna1[i] == dna2[i]) {
            matches++;
            printf("Position %d: %c = %c (MATCH)\n", i + 1, dna1[i], dna2[i]);
        } else {
            printf("Position %d: %c != %c (DIFFERENT)\n", i + 1, dna1[i], dna2[i]);
        }
    }
    
    double matchPercentage = ((double)matches / minLen) * 100;
    printf("\nMatch Percentage: %.2f%%\n", matchPercentage);
}

void searchPattern(struct Patient patients[], int count) {
    printf("\n=== Search Pattern ===\n");
    char pattern[MAX_DNA];
    getchar();
    printf("Enter DNA pattern to search (e.g., ATG): ");
    fgets(pattern, MAX_DNA, stdin);
    pattern[strcspn(pattern, "\n")] = 0;
    
    printf("\nPatients containing pattern '%s':\n", pattern);
    int found = 0;
    
    for (int i = 0; i < count; i++) {
        if (strstr(patients[i].dna, pattern) != NULL) {
            printf("- %s (ID: %d): %s\n", patients[i].name, patients[i].id, patients[i].dna);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No patients found with this pattern!\n");
    }
}

void rankByGCContent(struct Patient patients[], int count) {
    if (count == 0) {
        printf("No patients in database!\n");
        return;
    }
    
    struct Patient temp[MAX_PATIENTS];
    double gcValues[MAX_PATIENTS];
    
    for (int i = 0; i < count; i++) {
        temp[i] = patients[i];
        int g = 0, c = 0;
        int len = strlen(patients[i].dna);
        
        for (int j = 0; j < len; j++) {
            if (toupper(patients[i].dna[j]) == 'G') g++;
            if (toupper(patients[i].dna[j]) == 'C') c++;
        }
        gcValues[i] = ((double)(g + c) / len) * 100;
    }
    
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (gcValues[j] < gcValues[j + 1]) {
                struct Patient tempPatient = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = tempPatient;
                
                double tempGC = gcValues[j];
                gcValues[j] = gcValues[j + 1];
                gcValues[j + 1] = tempGC;
            }
        }
    }
    
    printf("\n=== Ranking by GC Content ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (ID: %d) - GC Content: %.2f%%\n", i + 1, temp[i].name, temp[i].id, gcValues[i]);
    }
}

void savePatientsToFile(struct Patient patients[], int count) {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    
    fprintf(file, "%d\n", count);
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%d,%s\n", patients[i].id, patients[i].name, patients[i].age, patients[i].dna);
    }
    
    fclose(file);
    printf("Data saved successfully!\n");
}

void loadPatientsFromFile(struct Patient patients[], int *count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("No previous data found. Starting fresh!\n");
        return;
    }
    
    fscanf(file, "%d\n", count);
    for (int i = 0; i < *count; i++) {
        fscanf(file, "%d,%49[^,],%d,%99[^\n]\n", &patients[i].id, patients[i].name, &patients[i].age, patients[i].dna);
    }
    
    fclose(file);
    printf("Data loaded successfully! (%d patients)\n", *count);
}

void menu() {
    printf("\n========== DNA PATIENT DATABASE ==========\n");
    printf("1. Add Patient\n");
    printf("2. View All Patients\n");
    printf("3. Search Patient by ID\n");
    printf("4. Search Patient by Name\n");
    printf("5. Analyze DNA Sequence\n");
    printf("6. Compare Two Patients' DNA\n");
    printf("7. Search DNA Pattern\n");
    printf("8. Rank Patients by GC Content\n");
    printf("9. Save and Exit\n");
    printf("==========================================\n");
    printf("Choose an option (1-9): ");
}

int main() {
    struct Patient patients[MAX_PATIENTS];
    int count = 0;
    int choice;
    
    loadPatientsFromFile(patients, &count);
    
    while (1) {
        menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addPatient(patients, &count);
                break;
            case 2:
                viewAllPatients(patients, count);
                break;
            case 3:
                searchPatientByID(patients, count);
                break;
            case 4:
                searchPatientByName(patients, count);
                break;
            case 5: {
                char dnaSeq[MAX_DNA];
                getchar();
                printf("Enter DNA sequence to analyze: ");
                fgets(dnaSeq, MAX_DNA, stdin);
                dnaSeq[strcspn(dnaSeq, "\n")] = 0;
                analyzeDNA(dnaSeq);
                break;
            }
            case 6:
                compareDNA(patients, count);
                break;
            case 7:
                searchPattern(patients, count);
                break;
            case 8:
                rankByGCContent(patients, count);
                break;
            case 9:
                savePatientsToFile(patients, count);
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}
