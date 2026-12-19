# Scans. No password, so keep the port inside the private network.
bind_socket = "*:11333";
# Otherwise who reaches the port could name a file of this machine to scan, and read it that way.
allow_file_and_shm_inputs = false;
