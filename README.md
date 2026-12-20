# Pico2-FreeRTOS-SMP-Template
A template repo for running FreeRTOS on a Pico2 with SMP


To clone this repo and get started, run
```PS
git clone --recurse-submodules https://github.com/CW32/Pico2-FreeRTOS-SMP-Template.git <Project_Name>
cd <Project_Name>
code .
```

And change `project(<Project_Name>, C CXX ASM)` to use your project name

To make this into a new repo, run:
```PS
git remote rename origin template
git remote add origin https://github.com/YourUsername/<YourProjectName>.git
```

If there is an error with ninja on the first build, open the command pallete (`ctrl+shift+p`) and run `CMake: Delete Cache and Reconfigure`, then select the pico option for compiler.