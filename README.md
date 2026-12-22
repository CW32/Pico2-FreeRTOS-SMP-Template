<!--
Name: Charles Waldron
Date: 12/22/2026
Desc: README documentation for BSI Pico 2 template repository
-->

# Pico2-FreeRTOS-SMP-Template
A template repo for running FreeRTOS on a Pico2 with SMP

The full Github repository can be found here <br>
<img src="./graphics/qrcode_github.com.png" alt="Link to https://github.com/CW32/Pico2-FreeRTOS-SMP-Template" height="25%" width="25%">

## Getting Started
Pre requisits: Raspberry Pi Pico Project extension

> [!NOTE] 
> The following steps are the for manual installiation. For automatic installiation, please use the build.py file. `build.py --help`

#### 1. Clone the repository
To clone this repo and get started, run:
```
git clone --recurse-submodules https://github.com/CW32/Pico2-FreeRTOS-SMP-Template.git <Project_Name>
cd <Project_Name>
code .
```

#### 2. Update the CMakeLists.txt project name
And change `project(<Project_Name>, C CXX ASM)` to use your project name

##### [Optional] Make your own copy of the repository
To make this into your own repository, run:
```
git remote rename origin template
git remote add origin https://github.com/YourUsername/<YourProjectName>.git
```

#### 3. Uploading to Pi Pico 2
In order to upload the code to the MCU for the first time, you must hold down the `BOOTSEL` button while plugging the Pico into the computer. On subsequent uploads when code is still running, it should be able to be flashed via the `Run Project (USB)` option in the Pico extension without unplugging.  

#### 4. Finishing Up
If the Raspberry Pi Pico Project extension does not load the `Project` dropdown, open the command pallete (`ctrl+shift+p`) and run
```
CMake: Delete Cache and Reconfigure
```
then go to the Raspberry Pi Pico Project extension and run `Import Project` to access the Compile and run features

<!-- MARK: Begin Documentation -->
<hr>
<br><br><br>

<h1 style="border-bottom: none; text-align: center;" align="center">EagleSat BSI C/C++ Style Guide</h1>
<h2 style="border-bottom: none; text-align: center;" align="center">Charles Waldron</h2>

<p align="center">
<img src="./graphics/EagleSat_Logo.svg" alt="EagleSat Logo" width="50%" height="50%" style="display: block; margin-left: auto; margin-right: auto;"> </p>
<br> <br>

This is meant to be a simple starting guide for ERAU Prescott EagleSat members to get on the same page for writing C/C++ code. This is far from exhastive, but should serve as a good basis and provides references to find more good resources on where to more guides with good information. Feel free to adap this on a per team basis.

### Chapters
<ul>
    <li>1. Indentation and Spacing</li>
    <li>2. Brackets</li>
    <li>3. Naming and Capitalization</li>
    <li>4. Commenting</li>
    <li>5. Macros</li>
    <li>6. References</li>
</ul>

<!--MARK: Indentation and Spacing -->
#### 1. Indentation and Spacing
Indentation is done with tabs and a tab is always worth 4 characters. 
Operators will have one space between characters except for the incrementation `++` or `--` which are attached to their respective variable. 

Ex:
```c
int expression = 1 + 2 + 3 + 4;
expression++;
```
<hr>
<br>

<!--MARK: Brackets-->
#### 2. Brackets
Brackets start on the line they are opening for. This is the same for `if`, `while`, `do while`, functions, `struct`, and so on.

Brackets are always included on if statements 

Good usage:
```c
if (expression) {
    statements;
}
```

```c
void MyExampleFunction(int arg) {
    statement;
}
```

Bad usage:
```c
while(condition)
{
    statement;
}
```
<hr>
<br>

<!--MARK: Naming and Capitalization-->
#### 3. Naming and Capitalization
##### 3.1 Variable and type naming
These rules come mostly from the 1994 NASA C code style guide (see References) due to how they help enchance code readability and give more information about types just by the name.

The exception comes from variable naming since camel case allows variables to be named after their respective types. Teams can decide to use the original snake case if they choose, and it is recommeneded for pure C code, so long as they are consistent.
<ul>
<li><b>Variables:</b> Use upper case words with a lower case first letter</li>
<li><b>Function Names:</b> Capitalize the first letter of every word</li>
<li><b>Constants:</b> Upper case words seperated by underscores</li>
<li><b>C Bindings:</b> Use the letter "c" followed by an underscore and the binding name</li>
</ul>

Ex:
```
open_database    variables       (original)
openDatabase     variables       (Modified)
ProcessError     function names
MAX_COUNT        constants
c_ephemrd        C bindings
```

It should also be said that variables should not have duplicate names even when they are on different scopes. While the compiler can tell them apart, they make it harder for a user to parse, especially after reading a few hundred to thousand lines of code.

##### 3.2 Prototypes
Proto types should be a direct copy of the function header they are representing. This means they provide a copy of the order and type of each arguement the function is expecting for maximum clarity. 

```c
//Prototype
int DoSomeProcess(int arg1, const char* arg2);

// Function
int DoSomeProcess(int arg1, const char* arg2) {
    process1
    process2
}
```
<hr>
<br>

<!--MARK: Commenting-->
#### 4. Commenting
Commenting should be done in the Doxygen style. These comments allow Doxygen to develop detailed documentation for the related functions and files. More infomation can be found here: https://www.doxygen.nl/
##### 4.1 File Header
```c
/**
 * @file NameOfTheFile.c
 * @brief Some simple text describing the file
 * @author Charles Waldron (waldroc1@my.erau.edu)
 * @date MM/DD/YYYY
 * @version 1.0.0
 * 
 * @details Some more detailed info for the file
 *          that can span over multiple lines.
 */
```

##### 4.2 Functions
```c

/**
 * @brief Execute some process
 * 
 * @details Some extra details about the args and what it expects + edge cases
 * 
 * @param[in] arg1 Some description for arg1
 * @param[in] arg2 Some description for arg2
 * 
 * @return Some information denoted by the int. Explain the error codes.
 */

int DoSomeProcess(int arg1, const char* arg2) {
    process1
    process2
}
```
<hr>
<br>

<!--MARK: Macros-->
#### 5. Macros
The use of macros should be limited to only when nessary and for basic definitions. Constants and basic expressions used for math may better be defined with `enums` or `const` variables since marcos are simple text subsitutions and can create undesireable orders of operations. 

```c
#define EXPR 10 + 5 / 2 * 3
static const int EXPR2 = 10 + 5 / 2 * 3;

int EXPR_SQUARE = EXPR * EXPR;
int EXPR2_SQUARE = EXPR2 * EXPR2;

// This will be false
(EXPR_SQUARE == EXPR2_SQUARE) ? printf("True") : printf("False");
```

Under <u><b>NO</u></b> circumstances be allowed to alter control flow of the code since it makes it dramatically harder to understand the code and for static analysis tools to trace it. Instead, use well structured code.
<hr>
<br>

<!--MARK: References-->
#### 6. References
This reference sheet is based off my personal experience coding as well as the two following style guides:

Jerry Donald and Jon Valett's C STYLE GUIDE from NASA
https://ntrs.nasa.gov/citations/19950022400

Greg Kroah's Linux kernel coding style
https://docs.kernel.org/process/coding-style.html

Please send any errors, corrections, or desired additions to waldroc1@my.erau.edu
<hr>
<p style="text-align: right" align="right">ERAU Prescott EagleSat<br>Charles Waldron 2026</p>