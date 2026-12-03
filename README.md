# Hospital Patient Management System

A console-based patient management program written in C. It stores patient records in a binary file and supports basic record management and billing.

## Features

- Add a new patient (duplicate IDs are rejected)
- Display all patients
- Search a patient by ID
- Update an existing patient's details
- Delete a patient record
- Generate a hospital bill for a patient
- Three payment modes (Cash, Card, Insurance) stored using a C `union`
- Persistent storage in a binary file (`patients.dat`)

## Concepts Used

- Structures and unions
- File handling (`fopen`, `fread`, `fwrite`, `fseek`, `remove`, `rename`)
- Pointers and functions
- Menu-driven programming with `switch`

## Requirements

- A C compiler such as GCC

## Compile and Run

```bash
gcc hospital_patient_management.c -o hospital
./hospital
```

On Windows:

```bash
gcc hospital_patient_management.c -o hospital.exe
hospital.exe
```

## Usage

When the program starts, a menu is shown:

```
===== HOSPITAL PATIENT MANAGEMENT =====
1. Add Patient
2. Display All Patients
3. Search Patient
4. Update Patient
5. Delete Patient
6. Generate Bill
0. Exit
```

Enter the number of the option you want. Patient data is saved automatically to `patients.dat` in the folder where you run the program.

## Patient Record Fields

| Field | Description |
|-------|-------------|
| ID | Unique patient ID |
| Name | Patient's full name |
| Age | Patient's age |
| Gender | Patient's gender |
| Disease | Disease or reason for visit |
| Doctor | Doctor assigned |
| Bill | Bill amount (Rs.) |
| Payment | Cash (receipt number), Card (last 4 digits), or Insurance (provider name) |

## Notes

- `patients.dat` is created at runtime and is not included in this repository.
- Only the last 4 digits of a card should be entered. Never enter full card numbers.

## License

This project is for educational purposes.
