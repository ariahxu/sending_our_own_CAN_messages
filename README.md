# sending_our_own_CAN_messages

Now that you know how to send CAN messages, you should be good to go. But if you're still having some trouble with understanding how to send a message, this tutorial should help you get a better understanding.

**This is for people who have just finished the previous tutorial: https://github.com/robofest-troy/get_started_with_CAN_on_Ubuntu**

## Different Ways

To send CAN messages, there are many different ways. But this tutorial is just going to talk about two ways to send CAN messages.

## Sending From Command Line

One of the ways to send  message, is to send it from the terminal in your computer. But before you do this, you have to enable CAN.

### Enabling CAN

**These commands are referenced from Nvidia (Link in Reference Section).**

Open your terminal and run: 

```bash
# load the CAN kernel drivers
modprobe can
modprobe can_raw
# for socketCAN
sudo apt-get install can-utils
```

## References

* https://docs.nvidia.com/jetson/archives/r35.4.1/DeveloperGuide/text/HR/ControllerAreaNetworkCan.html
* https://github.com/robofest-troy/get_started_with_CAN_on_Ubuntu
