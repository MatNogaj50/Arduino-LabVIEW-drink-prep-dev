# Project assumptions

The designed device pours three different liquids into the main container (equipped with a temperature probe) placed on a scale. The required proportions are entered and confirmed by the user through LabVIEW. The algorithm compares the measured scale values with the set values and decides which water pump (5V) needs to be turned on/off.

The drink is then passed through a cooling system if the measured temperature is higher than the desired value set in LabVIEW. The user must end the procedure by confirming the current temperature is satisfactory and the last water pump is activated to pour the cooled drink from the container into a mug.

All measured values of weight and temperature are plotted during the simulation and saved to one file at the end.

The code in Arduino IDE is responsible for switching operating modes of the device (water pumps and cooling system activation) and sending the temperature measurement to the program in LabVIEW.


The project was completely designed and realised using the laboratory equipment which led to some limitations in the final implementation (photos are also attached to the project).
