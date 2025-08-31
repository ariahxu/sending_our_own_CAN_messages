# include <iostream> // For console output (e.g., "Hello World !")
# include <unistd.h> // For close ()
# include <net/if.h> // For if_nametoindex ()
# include <sys/socket.h> // For socket (), bind (), sendto ()
# include <linux/can.h> // For CAN_RAW , struct can_frame
# include <linux/can/raw.h> // For CAN_RAW_FD_FRAMES
# include <cstring> // For memset ()
# include <sys/ioctl.h> // Correct header for the ioctl () function

int main () {
  int s;
  struct sockaddr_can addr;
  struct can_frame frame;
  struct ifreq ifr;

  // 1. Create a CAN socket
  s = socket (PF_CAN , SOCK_RAW , CAN_RAW );
  if (s < 0) {
    perror ("Error creating socket ");
    return 1;
  }
  
  // 2. Specify the CAN interface (e.g., "can0 ")
  strcpy (ifr.ifr_name , "can0"); // Replace "can0" with your CAN interface name
  ioctl(s, SIOCGIFINDEX , &ifr);

  addr. can_family = AF_CAN ;
  addr. can_ifindex = ifr. ifr_ifindex ;
  
  // 3. Bind the socket to the CAN interface
  if (bind(s, (struct sockaddr *)&addr , sizeof (addr)) < 0) {
    perror ("Error binding socket ");
    close(s);
    return 1;
  }
  
  // 4. Prepare the CAN frame
  frame.can_id = 0x401; // CAN ID
  frame.can_dlc = 8; // Data Length Code (number of data bytes)
  frame.data[0] = -0x35;
  frame.data[1] = 0x55;
  frame.data[2] = 0x00;
  frame.data[3] = 0x00;
  frame.data[4] = 0x00;
  frame.data[5] = 0x00;
  frame.data[6] = 0x00;
  frame.data[7] = 0x00;

  
  // 5. Send the CAN frame
  // Remember to send the frame constantly because the motor will stop if there is only one frame
  bool repeat = true;
  while(repeat == true) {
    if (write(s, &frame , sizeof (struct can_frame )) < 0) {
      perror ("Error sending CAN frame");
      close(s);
      return 1;
    };
    
    // Add a delay to avoid bus congestion
    usleep(100000); // 100 milliseconds
    
  };
  
  std :: cout << "CAN '-13653' frame sent successfully on can0." << std :: endl;
  
  // Close the socket
  close(s);
  return 0;
}
  
