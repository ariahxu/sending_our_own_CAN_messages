# sending_our_own_CAN_messages

Now that you know how to send CAN messages, you should be good to go. But if you're still having some trouble with understanding how to send a message, this tutorial should help you get a better understanding.

**This is for people who have just finished the previous tutorial: https://github.com/robofest-troy/get_started_with_CAN_on_Ubuntu**

## Different Ways

To send CAN messages, there are many different ways. But this tutorial is just going to talk about two ways to send CAN messages.

## Enabling CAN

**These commands are referenced from Nvidia (Link in Reference Section).**

To enable CAN, open your terminal and run: 

```bash
# load the CAN kernel drivers
modprobe can
modprobe can_raw

```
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

## Sending From Command Line

One of the ways to send message, is to send it from the terminal in your computer. For this part you will need to open the link below and follow similar steps to the Loopback Test Section (Link in Reference Section)

Your sending terminal should have no output.

Your receiving terminal should look something like this:

![receiver_terminal_output](receiver_terminal_output.png "get_started_with_CAN_on_Ubuntu")

## Transmitting CAN Message in C++

Another way to send CAN messages is through programs. This is what we need to run our robot. Download send_msg.cpp and put it somewhere dedicated to CAN.

This C++ file can be built on the command line with:

```bash
# Install building tools if you have not already done so
sudo apt update
sudo apt install build-essential
g++ send_msg.cpp -o send_msg
```

Now, we can run the code with:

```bash
./send_msg
```

And it should return:


```bash
CAN 'Hello World!' frame sent successfully on can0.
```


## References

* https://docs.nvidia.com/jetson/archives/r35.4.1/DeveloperGuide/text/HR/ControllerAreaNetworkCan.html
* https://notes.rdu.im/system/linux/canbus/#loopback-test
* https://github.com/robofest-troy/get_started_with_CAN_on_Ubuntu
