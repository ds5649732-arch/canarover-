# canarover-
A rover for worker working in sewers .
<img width="1591" height="862" alt="Screenshot 2026-12-08 224455" src="https://github.com/user-attachments/assets/d0a48eb4-f957-4538-9284-bd4b4776aff2" />




This project is aimed to make an experimental rover that can measure levels of harmful gases in any sewer before workers enter in it and if the levels of gases is high it would raise an alarm to start the fan installed in sewers .

NOTE: Also this is a prototype and cannot measure oxygen and carbon dioxide or can be tested in real sewers .

It uses different sensors such as :

MQ-04 modules,

MQ-136,

MQ-135,
 
DHT-11.

WORKING MACHANISM :

The handler of rover will drive it to sewer (enclosed tunnel of thermocol) and their it will be tested by using senitizer because using hydrogen sulphide is really dengrous and toxic , while the reason not to use 99% isopropyle alchohol because it is not available to a student in my area and it takes its readings .
After sensors installed in the arm of rover record the readings of gas in sewer (for this prototype an enclosed tunnel made with cardboards ) these readings will be processed by the arduino R3 SMD onboard (brain) and if readings are within safe limits it will glow green light and if readings are higher then safe limits red light will glow and buzzer will go high and the operators gets a signle to start the ventillation fan . Also first 3 minutes sensors will get warm and take readings of normal safe air around then will proceed to check harmful air in tunnel , and while sensors are getting warm a yellow or white light can glow to indicate that .

<img width="1600" height="1204" alt="WhatsApp Image 2026-12-09 at 9 43 15 PM" src="https://github.com/user-attachments/assets/092c705e-c0d6-4381-87a4-3b6e2213d67a" />


<img width="980" height="1600" alt="WhatsApp Image 2026-12-09 at 9 45 56 PM" src="https://github.com/user-attachments/assets/012241d9-473e-479b-9f0b-c22f9d9f4b5f" />


<img width="1600" height="1204" alt="WhatsApp Image 2026-12-10 at 4 52 51 PM" src="https://github.com/user-attachments/assets/e9b8cd90-f9cc-473d-80cc-0b2587721952" />

PURPOSE :

This project has a very simple purpose to make a simple experimental rover that can measure levels of harmful gases in sewers before workers enter it and if it comes above safe limit set in rover it will raise alarm and start an exhaust fan installed near manhole to create ventilation in sewer . 

Through this kind of rovers we can ensure safety of worker who enters sewers to repair them or for any other work.

And ofcourse canarover will not enter an actuall sewer for testing rather I will make an sewer like closed structure to test the rover .

WHY I MADE IT ?

In india cleaning sewers manually by a human is very common and in most cases workers die because of toxic gas they have inhale for such a long time so I tought to find a solution to this problem then I came up with this idea ,although my rover is not first rover to be made for this purpose but i think that I should  even try to make one . 

Here is screenshots of 3D model of this rover :
<img width="1007" height="863" alt="Screenshot 2026-12-08 224417" src="https://github.com/user-attachments/assets/f8409814-b445-4f68-9055-95a6cfb49759" />
<img width="1387" height="835" alt="Screenshot 2026-12-08 224353" src="https://github.com/user-attachments/assets/b83e8ee3-0bec-4ca8-8655-730d4ccceab9" />


And here is link to my CAD model:
https://cad.onshape.com/documents/1b7780c68fd2810e81bc9ca3/w/b5483dfb1464f8a70e1c5107/e/dc1e1bf72f1df7b90567e841?renderMode=0&uiState=6b0b09def5d9b12dee7af5e1

Wiring of this project is very simple,and to power sensors and driving motors different power sources are used to make things even simpler .

<img width="7192" height="4542" alt="canarover-wiring-png" src="https://github.com/user-attachments/assets/5abd3bcb-c05f-4377-a4b2-dd2e2a32fa09" />

Here is also a catch that to make this rover I had used claude in some parts of my code because I could not understand how to write code for sensor so I used claude to understand that part and writing the code .
