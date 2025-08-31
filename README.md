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
sudo modprobe can
sudo modprobe can_raw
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

## Transmitting CAN Message in C++

Another way to send CAN messages is through programs. This is what we need to run our robot. Download send_msg.cpp and put it in dedicated to CAN.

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
CAN '-13653' frame sent successfully on can0.
```


## References

* https://docs.nvidia.com/jetson/archives/r35.4.1/DeveloperGuide/text/HR/ControllerAreaNetworkCan.html
* https://notes.rdu.im/system/linux/canbus/#loopback-test
* https://github.com/robofest-troy/get_started_with_CAN_on_Ubuntu
