# Stop-and-Wait and Selective-Repeat

The client can download a video file from the server using stop-and-wait or selective-repeat mechanism through a UDP socket. 

Detail is in readme.pdf.

## Environment
Ubuntu 20.04

## Running
1.Move out the client.c and server.c from the folder whose name is the mechanism you want.

2.Run below command.
```
make all
sudo ./server 9999
./client
```

3.
For Stop-and-wait:
![alt text](assets/image.png) 

For Selective-repeat:
![alt text](assets/image-1.png)
