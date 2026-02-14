
unsigned long prevTime = 0, prevTime2 = 0, prevTime3 = 0; //prev times for interval checkings
float previousValue = 0; // previous average value of force sensor stored here
int counter = 0, num = 0; 
const unsigned long interval= 3000, interval2 = 2000, interval3 = 10000; //intervals for how long the piezo or fsr works
float sensor1 = 0;
bool flag = false; // flag for piezo sensor to check total number of spikes
float avg;
bool flag2 = false; // to turn off the buzzer
int piezoval = 0;


void setup() {

    pinMode(A0, INPUT);
    pinMode(A1, INPUT);
    pinMode(4, OUTPUT); 
    Serial.begin(9600);

}


void loop(){
    unsigned long currTime = millis(); // reads the time this loop starts.

    if (currTime - prevTime >= interval) { //readsvforce sensor data once every interval;
            prevTime = currTime;
            counter += 1;
            sensor1 += analogRead(A0);
            
    }

    piezoval = analogRead(A1);

    if (piezoval>700 && !flag) { // in case of sudden spike; it goes into a two second window where it checks the number of spikes 
        flag = true;
        prevTime2 = currTime;
        num = 0;
    }

    if (flag) {
        if (currTime - prevTime2 <= interval2) { // checks the number of spikes
            if (piezoval>700) {
                num += 1;
            }
        } else {
            flag = false; // so that this block of code doesn t run multiple times when not needed.
        }
    }
    if (num != 0  && !flag){ // this is where output block starts.
        if ( counter>5){
            avg = sensor1/counter;
        } else {
            avg = (previousValue + sensor1)/(counter+1);
        }

        if ( avg>800 && num>7){ // output block; for future convinience.
            digitalWrite(4, HIGH); // and other outputs highs here
            num = 0;
            flag2 = true;
            prevTime3 = currTime;


        }
    }

if (flag2) {
        if (currTime - prevTime3 <= interval3) { // it prints this for the interval3
            Serial.println("take care of it");
        } else {
            digitalWrite(4, LOW); // all output turned low here
            flag2 = false; // so that this block of code doesn t run multiple times when not needed.
        }
    }


    if (counter == 10) { //only when 10 readings are added do we make average of this round
        previousValue = sensor1/10;
        counter = 0;//counter and sensor1 resets once average is taken
        sensor1 = 0;
    }



