# M5Stack RollerCAN PID controller tuning [STM32C562RE]

![M5Stack RollerCAN project](/Assets/Images/m5stack_rollercan_mx2_project.JPG)

My idea was to use them as [the ball balancing platform](https://github.com/ufnalski/ak4183_resistive_touch_g431kb) actuators. Read the bloody manual, Bartek! The maximum torque is 0.065 Nm. It's roughly 100 g at 6.5 cm lever arm - too little for my table with a steel ball. No worries. We are going to use them at the lab as initially intended, i.e. to get familiar with CAN communication, PID controllers and haptic rotary knobs. Here a rotary encoder with detents to provide tactile feedback is demonstrated.

![M5Stack RollerCAN PID controller in action](/Assets/Images/m5stack_rollercan_in_action.jpg)
![M5Stack RollerCAN PID controller tuning serial plotter](/Assets/Images/pid_position_serial_plotter.JPG)

# Missing files?
Don't worry. Just open the .ioc2 file in STM32CubeMX2 and hit the yellow button to generate the IDE project. Then open the project in STM32CubeIDE for Visual Studio Code and build it.

# Libraries
* [M5Stack RollerCAN BLDC drive barebone demo](https://github.com/ufnalski/m5stack_rollercan_barebone_g431kb)
* [RollerCAN library in C for STM32/HAL](https://github.com/Waldek997/RollerCAN) (Waldek997)

# Steer-by-wire and force feedback
* [Networked Steering With "Steer-by-Wire"](https://www.zf.com/mobile/en/technologies/by_wire/stories/sbw.html) (ZF)
* [ZF Steer-by-Wire: Driving Innovation in a New Direction](https://press.zf.com/press/en/releases/release_89553.html) (ZF)
* [Why Drive-by-Wire is the Future of Vehicle Steering](https://www.arnoldnextg.com/unternehmen/blog/why-drive-by-wire-is-the-future-of-vehicle-steering) (Arnold NextG)
* [Force Feedback - The Future of Steering Precision](https://www.arnoldnextg.com/company/blog/force-feedback-the-future-of-steering-precision) (Arnold NextG)

# Call to action
Create your own [home laboratory/workshop/garage](http://ufnalski.edu.pl/control_engineering_for_hobbyists/2026_dzien_otwarty_we/Dzien_Otwarty_WE_2026_Control_Engineering_for_Hobbyists.pdf)! Get inspired by [ControllersTech](https://www.youtube.com/@ControllersTech), [DroneBot Workshop](https://www.youtube.com/@Dronebotworkshop), [Andreas Spiess](https://www.youtube.com/@AndreasSpiess), [GreatScott!](https://www.youtube.com/@greatscottlab), [bitluni's lab](https://www.youtube.com/@bitluni), [ElectroBOOM](https://www.youtube.com/@ElectroBOOM), [Phil's Lab](https://www.youtube.com/@PhilsLab), [atomic14](https://www.youtube.com/@atomic14), [That Project](https://www.youtube.com/@ThatProject), [Paul McWhorter](https://www.youtube.com/@paulmcwhorter), [Max Imagination](https://www.youtube.com/@MaxImagination), [Nikodem Bartnik](https://www.youtube.com/@nikodembartnik), [Stuff Made Here](https://www.youtube.com/@StuffMadeHere), [Mario's Ideas](https://www.youtube.com/@marios_ideas), [Aaed Musa](https://www.aaedmusa.com/), [Haase Industries](https://www.youtube.com/@h1tec), [Marcin Plaza](https://www.youtube.com/MarcinPlaza), and many other professional hobbyists sharing their awesome projects and tutorials! Shout-out/kudos to all of them! Promote [README-driven learning](http://ufnalski.edu.pl/proceedings/sene2025/Ufnalski_PE_formatted_SENE_2025.pdf).

> [!WARNING]
> STM32C5 series - do try it at home and experiment with electric drives to get force feedback in haptic knobs :grey_exclamation:

220+ challenges to start from: [Control Engineering for Hobbyists at the Warsaw University of Technology](http://ufnalski.edu.pl/control_engineering_for_hobbyists/Control_Engineering_for_Hobbyists_list_of_challenges.pdf).

Stay tuned!

0xBU
