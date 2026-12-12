# assembler

this maman is ment to be a assembler implementation by _**Noa Avitan**_ at `noaavi107@gmail.com` 

## compilation
to compile this code run:
``` 
make
```

## running the assembler
to run the assembler you need at least one `.as` file (or more)
```
./build/assembler [one or more .as file]
```
for every valid file given as input to the assembler this will result in four new files with the same name as the input file and with the new extentions: `.am`, `.ob`, `.ext` and `.ent`

## handling errors
in case of errors in the assembly file, i continue to parse and print the errors i spotted,
in case of fatel error (like a failed malloc), program will exit. 

## structure 
the code is structures (as recommended in maman14) in 3 parts:  
- **pre proccesor** 
  - handles macros
- **processor** 
  - handles converting the raw assembly into machine code in two passes
    - first pass - collects the labels and checks general validity
    - second pass - checks labels again and builds the data and code image
---

### headers structure
- **dynamic_string** - dynamic allocation of string to make working with strings easier
- **check_inputs** - handles validity checks for the input assembly lines
- **error_handling** - a struct for managing error collected during the check of the assembly file
- **file_handeling** - handles write to the files (including encoding the data and code image onto the files)
- **preproccessor** - handles the macros as stated above
- **proccessor** - handles the *first pass* and *second pass* as stated above  
- **program_data** - hold the code section and data section of the assembly program
- **symbol_table** - hold all the symbols found in the assembly file and their values and attributes
