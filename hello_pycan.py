import can

# 1. Connect to the CAN interface (socketcan channel 'can0')
bus = can.Bus(interface='socketcan', channel='can0')

# 2. Create a CAN message:
# arbitration_id=0x123 (standard 11-bit ID),
# data bytes = [0x11, 0x22, 0x33],
# extended ID flag = False (meaning it's a standard frame, not 29-bit ID).
msg = can.Message(arbitration_id=0x123, data=[0x11, 0x22, 0x33], is_extended_id=False)

try:
  bus.send(msg)
  print(f"Sent message with ID 0x{msg.arbitration_id:X}")
except can.CanError:
  print("Failed to send message")

# 3. Try to receive a message from the CAN bus.
# We'll wait up to 1 second for a message.
received_msg = bus.recv(timeout=1.0)
if received_msg:
  print(f"Received message: ID=0x{received_msg.arbitration_id:X}, Data={received_msg.data.hex()}")
else:
  print("No message received within timeout")
