# Class Routine Conflict Checker Using C

**Course:** CSE173 Discrete Mathematics, Section 4
**Student:** Md Asaduzzaman (ID: 2522402)
**Group:** Individual
**Mathematical Concept:** Set theory (universal set, subset, intersection, union, complement)

## Project Description

When students choose sections of several courses, two classes can meet on the same day at overlapping times. This program finds every such clash automatically and also shows the free time left in a day.

The teaching day from 08:00 to 20:00 is treated as a **universal set U** of 720 minutes. Each class is the **set of minutes** it occupies. Two classes on the same day clash exactly when their sets intersect:

```
Class A    = { x in U | start <= x < end }
Conflict   <=>  A ∩ B ≠ ∅
Clash time =  |A ∩ B|  minutes
Free time  =  U − (A1 ∪ A2 ∪ ... ∪ An)
```

The end minute is not part of a class, so a class ending at 09:30 and one starting at 09:30 do **not** clash.
Each set is stored as a 0/1 array of 720 cells (its characteristic function), so intersection, union and complement are simple loops.

## Features

- Menu-driven console interface
- Add a class: course code, course name, day, start time, end time
- Instant clash warning when a new class overlaps an existing one
- View the routine sorted by day and start time
- Check every pair of classes and print the common time (A ∩ B) of each conflict
- Show free time slots of a day with a minimum length you choose
- Load a routine from a text file and save it back
- Delete a class
- Input validation: menu numbers, day 1–7, `HH:MM` time format, 08:00–20:00 limit, end after start

## Repository Structure

```
Class_Routine_Conflict_Checker_Using_C/
├── main.c                    C source code
├── README.md                 this file
├── requirements.txt          tools needed
├── data/
│   ├── sample_routine.txt    8-class sample routine (4 conflicts)
│   └── stress_test_50.txt    50 random classes (307 conflicts)
├── support/                  figures, flowcharts, test log, data format
└── others/
    ├── Update_Report.pdf
    ├── Final_Report.pdf
    ├── Update_Presentation.pptx
    ├── Final_Presentation.pptx
    └── Demo_Video.mp4
```

## Compilation

Any C compiler works (GCC, MinGW, Code::Blocks, Dev-C++).

```bash
gcc main.c -o routine
```

On Windows with MinGW:

```bash
gcc main.c -o routine.exe
```

## Usage

Run the program **from the repository folder**, so that option 5 can find `data/sample_routine.txt`:

```bash
./routine          # Linux / macOS
routine.exe        # Windows
```

Menu:

```
 1. Add a class
 2. View routine
 3. Check conflicts (A n B)
 4. Show available time slots
 5. Load sample routine from file
 6. Save routine to file          (writes data/my_routine.txt)
 7. Delete a class
 0. Exit
```

Quick test: choose **5** (load the sample), then **3** (check conflicts), then **4** with day **2** (Sunday) and **30** minutes.

Days are numbered 1 = Saturday, 2 = Sunday, 3 = Monday, 4 = Tuesday, 5 = Wednesday, 6 = Thursday, 7 = Friday.

### Data file format

One class per line, fields separated by `|`. Lines starting with `#` are comments.

```
CODE|Course Name|Day|Start|End
CSE173|Discrete Mathematics|2|08:00|09:30
```

To try the stress test, copy `data/stress_test_50.txt` over `data/sample_routine.txt` (keep a backup) and choose option 5.

## Sample Output

```
  CONFLICT 1 on Sunday
    A = CSE115 09:40-11:10
    B = MAT120 10:30-12:00
    A n B = 10:30-11:10  (40 minutes)
```

## References

1. K. H. Rosen, *Discrete Mathematics and Its Applications*, 8th ed., McGraw-Hill, 2019.
2. B. W. Kernighan and D. M. Ritchie, *The C Programming Language*, 2nd ed., Prentice Hall, 1988.

AI use: Claude (Anthropic) was used to help draft the code and documentation; all code was compiled and tested.
