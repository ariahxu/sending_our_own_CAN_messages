# Overview

Now that you know how to send CAN messages, you should be good to go. But if you're still having some trouble with understanding how to send a message, this tutorial should help you get a better understanding. To send CAN messages, there are many different ways. But this tutorial is just going to talk about two ways to send CAN messages. For this example I will be referencing IMR Motor Control (Link in References Section). In this, we will be send messages in hexa decimal. We will be using the following tutorial: [CAN Message Calculation](https://github.com/robofest-troy/homework_CAN_message_calculation).

**This is for people who have just finished the previous tutorial: https://github.com/robofest-troy/get_started_with_CAN_on_Ubuntu**

## Table of Contents

Link to the Sending CAN messages through Command Line: [CAN messages through Command Line](#sending-from-command-line).

Link to the Transmitting CAN messages in C++: [Transmitting CAN messages in C++](#transmitting-can-message-in-code).

## Enabling CAN

**These commands are referenced from Nvidia (Link in Reference Section).**

To enable CAN, open your terminal and run: 

```bash
# load the CAN kernel drivers
sudo modprobe can
sudo modprobe can_raw
```

---

## Bringing Up CAN

By default, all CAN interfaces are down by default, and we need to bring them up before use it. To do this, run: 

```bash
# set bitrate
sudo ip link set can0 type can bitrate 500000
sudo ip link set can0 up
```
To see if a CAN is up or not, send a message using it as shown below:

```bash
# send on one terminal
cansend can0 123#abcdabcd
```

If there is nothing returned, that means it is working.

---

## Sending From Command Line

**Under Construction**

One of the ways to send message, is to send it from the terminal in your computer. For this part you will follow similar steps to the Loopback Test Section (Link in Reference Section). But, I'm just going to write it with the changes so you don't have to figure out what to change.

### Loopback Test

You can use the loopback mode to test if PiCAN2 is working properly. You need to enable the loopback mode first.

```bash
sudo ip link set can0 down
sudo ip link set can0 type can loopback on
sudo ip link set can0 up type can bitrate 1000000
```

Now open two terminals, one as sender and one as receiver.

In the receiver terminal, write:

```bash
candump can0
```

In the sender terminal, write:

```bash
cansend can0 0x401#-13653
```

### Output

Your sending terminal should have no output.

Your receiving terminal should look something similar to:

![receiver_terminal_output](receiver_terminal_output.png "sending_our_own_CAN_messages")

Obviously, the output, instead, would be -13653.

### Turning off Loopback Mode

To turn off the loopback mode, run:

```bash
sudo ip link set can0 down
sudo ip link set can0 type can loopback off
sudo ip link set can0 up type can bitrate 1000000
```

---

## Transmitting CAN Message in Code

Another way to send CAN messages is through programs. This is what we need to run our robot. Download send_msg.cpp and put it in dedicated to CAN.

**Please note, you can also write this in Python and code may not be accurate**

This C++ file can be built on the command line with:

```bash
g++ send_msg.cpp -o send_msg
```

Be sure to install building tools if you have not already done so with:

```bash
sudo apt update
sudo apt install build-essential
```

Now, we can run the code with:

```bash
./send_msg
```

And it should return:

```bash
CAN '-13653' frame sent successfully on can0.
```

## References

* [Controller Area Network](https://docs.nvidia.com/jetson/archives/r35.4.1/DeveloperGuide/text/HR/ControllerAreaNetworkCan.html)
* [Loopback Test](https://notes.rdu.im/system/linux/canbus/#loopback-test)
* [get_started_with_CAN_on_Ubuntu](https://github.com/robofest-troy/get_started_with_CAN_on_Ubuntu)
* [Generated Code Reference](https://www.google.com/search?q=how+to+send+the+same+can+frame+in+c%2B%2B+code&client=ubuntu-sn&hs=8fs&sca_esv=1f08cea1075aad4d&channel=fs&sxsrf=AE3TifOHJLaTXNMl3KYW0dQ3-zk60f2K4w%3A1756668955172&udm=50&fbs=AIIjpHxU7SXXniUZfeShr2fp4giZud1z6kQpMfoEdCJxnpm_3W-pLdZZVzNY_L9_ftx08kwv-_tUbRt8pOUS8_MjaceHuSAD6YvWZ0rfFzwmtmaBgLepZn2IJkVH-w3cPU5sPVz9l1Pp06apNShUnFfpGUJOF8p91U6HxH3ukND0OVTTVy0CGuHNdViLZqynGb0mLSRGeGVO46qnJ_2yk3F0uV6R6BW9rQ&aep=1&ntc=1&sa=X&ved=2ahUKEwjrnr7o5bWPAxVPMdAFHTInAS8Q2J8OegQIERAD&biw=1854&bih=963&dpr=2&mtid=JKS0aO7xJrquptQPlvmQgA4&mstk=AUtExfABw4y-2KQecQlqdbrCYK35jjV00lMyUL02bbfrTtgSjV_SWWohcbm7i3CKNu_ALwG13Iw3MmaKiWlw73aybDLqdor87GjZ-jsdyk5TFKopaN_5DE2iGLBKax8vtn0qHLLQ3uisHpc34VO-Pi6rkcfy2BhNOuY71aOk1paE_8RlXKGRgUj9bk1uGrq2djf6bD-isbb1bg7cUImziAWtG-g338Td4tY_uZq-s5YIKWlakHG0B4jTZz-yJuwI8YEqG5_UJ68LyZeexC-QJm8Bji4bS-7uS8DYSBuYFIRypRBJ7B1tbQjmA464mhk5GC8pCYZskWrkTOHTVHPKe_ES7dZnixfEgIgTWcWqPHqCnm8XPQfogXjf3OGSwqxT3xgaPXyPrdt3Gb9cWeJXEYUX1Vy1610_5Nn7yTOXt48BxAlwEs77J8Dztog20VRLvBMo-MeKNduVhRc&csuir=1)
* [IMR Page 45](https://www.infineon.com/assets/row/public/documents/24/44/infineon-ug091243-mobile-robot-imr-motor-control-using-demo-imr-mtrctrl-v1-and-demo-angle-sens-v1-usermanual-en.pdf)
* [CAN Message Calculation](https://github.com/robofest-troy/homework_CAN_message_calculation)
