# Tiva-C-VGA

The project centers around generating a valid VGA signal capable of driving a display to show basic graphics. VGA is a widely used and easy to interface display an image or video onto a display. Our goal is to produce proper VGA synchronization signals and pixel data to render simple elements such as text, geometric shapes and test patterns on a standard 800x600 @60 Hz VGA monitor which typically requires a 40 MHz pixel clock. 

Using Tiva C’s PWM generates accurate horizontal and vertical sync pulses to maintain a stable pixel clock to ensure the display receives consistent and correctly formatted video frames. In addition to producing the synchronization signals, the project also focuses on designing a pixel generation pipeline that can output color data based on programmable patterns or drawing logic. This includes implementing simple rasterization techniques for rendering shapes, static images, text, etc.

# Project Architecture
![architecture.png](./architecture.png)

##  Pixel Frame Buffer (μDMA)
The Pixel Frame Buffer is what holds the pixel data for the display. Tiva C’s μDMA module allows it to send data quickly without CPU overhead. Using the Tiva C’s micro-DMA (μDMA) controller allows these pixel data transfers to occur automatically, without continuous CPU intervention. This dramatically reduces CPU load and ensures that pixel data can be streamed out at a consistent and reliable rate.

## Synchronous Serial Interface (SSI)
The Synchronous Serial Interface (SSI) is used as an efficient method to serialize color information before it reaches the GPIO pins. Since VGA requires extremely precise timing, SSI helps ensure that bits are clocked out at a predictable rate. By coordinating with the frame buffer and timing logic, the SSI module ensures that each pixel’s color data is delivered exactly when needed, aligning with the ongoing horizontal scan of the VGA signal.

## HSYNC & VSYNC PWM
The horizontal and vertical sync signals use PWM in order to drive a pulse periodically to set a resolution to the display and synchronize where pixels are located on screen. These signals define when each scanline begins and when a new frame starts. The Tiva C’s PWM (Pulse Width Modulation) module can generate extremely accurate periodic pulses, making it ideal for producing sync waveforms.

## VGA Display
The VGA display is the visual output by showing colors on a monitor by lighting up led pixels. Each pixel on the screen is driven by analog voltage levels corresponding to red, green, and blue intensity values. When combined with the sync pulses, the monitor reconstructs a stable raster image from the incoming signals. As the frame buffer feeds pixel data through GPIO driven color channels and timing modules maintain synchronization, the VGA display lights its internal subpixels to produce smooth graphics.

# Final Video Output Pictures
![Hi-FillRect](./Hi-FillRect.png)
![IMG_5318](./IMG_5318.jpeg)
![IMG_5319](./IMG_5319.jpeg)
![IMG_5320](./IMG_5320.jpeg)

# Project Summary
At the time of the demo, our VGA system was working properly and we were able to generate stable horizontal and vertical sync pulses, allowing us to project our project on a 100×60 @ 60 Hz VGA display with black and white colors. 
The hardware we used for this project included various female to male jumper cables, Tiva C, breadboard, led lights (optional), VGA breakout board, VGA female to male connector and a VGA cable display. If a VGA capable display was not available, instead of connecting the VGA breakout board to a VGA cable to the display, we instead used a VGA to HDMI converter, a HDMI capture card and a computer to capture the VGA signal while using OBS Studio to act as our VGA capable monitor.

We verified the output by connecting the VGA signal to a video capture device and displaying it through OBS Studio, which allowed us to project the VGA output onto our computer during the demo. We displayed three different text screens which were Hi, BYE and a manual ticking timer. Using the SW1 button on Tiva C, we could switch between these screens which would toggle between either the message “Hi” or “BYE”. We also created a working timer which would display on the screen by pressing SW2. The timer has seconds, minutes and hours. Utilizing the 7 Segment Display from a previous lab, we extended the code in order for it to work with our VGA display. SW2 has two different actions. When the timer is not shown on screen, the timer would now show on screen upon pressing the button SW2. While the timer is on screen, clicking the SW2 button would increment the timer by 1 acting like a timer. 

One of our biggest challenges was implementing color changes for our text. Our code was very close to handling synchronous colors, but we ran into an issue where the updated colors would not display correctly on the VGA output. The colors would be all out of sync and showed an incorrect image. Turns out the CPU was the bottleneck and every time we called a function to enable the data to flow through the GPIO pins, it would pause the program and wait for the data to start flowing through. There was no way to get them sync up at the same time. One solution we could’ve implemented was by shifting the pixel color data separately from its pixel data. However we realized that we would be out of time to fix this bug and decided to go with a black and white color palette. By putting all of the RGB pins in the same pinout, it now displays only a black and white image. 

Our memory usage for the project was within the limits of the Tiva C hardware.The final project used 20,686 bytes of flash memory which was about 7%. The SRAM usage was 16,739 bytes which was about 51%. Most of the SRAM usage was due to the frame buffer we used to hold the pixels for the VGA output.

Overall, we spent around ~15 hours completing this lab. A large amount of the time we spent on debugging the different types of issues we ran into such as uDMA and SSI. The easiest part of the project was creating the different texts on the screen as well as wiring the breadboard. Also, creating the different codes and connecting the tiva c to vga display also took us a while as well as figuring out what pins to connect to the tiva c hardware. Lastly, this project in general was a fun and interesting one. We learned a lot from it and enjoyed working on it.