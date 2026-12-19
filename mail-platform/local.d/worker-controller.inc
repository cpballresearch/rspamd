# Learning and statistics.
bind_socket = "*:11334";
password = "{= env.PASSWORD =}";
enable_password = "{= env.PASSWORD =}";
# Otherwise who reaches the port could name a file of this machine to scan, and read it that way.
allow_file_and_shm_inputs = false;
