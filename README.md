# Pico2-FreeRTOS-SMP-Template
A template repo for running FreeRTOS on a Pico2 with SMP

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

#### 3. Finishing Up
If the Raspberry Pi Pico Project extension does not load the `Project` dropdown,


Open the command pallete (`ctrl+shift+p`) and run
```
CMake: Delete Cache and Reconfigure
```
then go to the Raspberry Pi Pico Project extension and run `Import Project` to access the Compile and run features