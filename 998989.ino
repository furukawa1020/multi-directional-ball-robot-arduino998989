#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#define BNO055_SAMPLERATE_DELAY_MS (100)

// Check I2C device address and correct line below (by default address is 0x29 or 0x28)
//                                   id, address
Adafruit_BNO055 bno = Adafruit_BNO055(-1, 0x28);
  /*ボール*/
 double F= A0; /*前*/
 double B= A3; /*左*/
 double C= A4; /*右*/
 double D= A5; /*後ろ*/
 double W= 0;/*右斜めez前*/
 double U= 0;/*右斜め後ろ*/
 double O= 0;/*左斜め前*/
 double P= 0;/*左斜め後ろ*/
 double g= 0;
 double h= 0;
 double i= 0;
 double j= 0;
 double x= 0;
 double y= 0; 
 double e= 0;
 
 double k= 0;
 double l= 0;
 
 double m= 0;
 double n= 0;
 
 double q= 0;
 double r= 0; 
 
 double s= 0;
 double v= 0;

  /*方向*/
  double a=0;
  double azen = 0;
  double akou = 0;
  double bzen = 0;
  double bkou = 0;
  double czen = 0;
  double ckou = 0;
  double dzen = 0;
  double dkou = 0;

  
  
void setup(void)
{
  Serial.begin(115200);
  Serial.println("Orientation Sensor Raw Data Test"); Serial.println("");

  
  if(!bno.begin())
  {
    
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
    while(1);
  }

 
  int8_t temp = bno.getTemp();
  Serial.print("Current Temperature: ");
  Serial.print(temp);
  Serial.println(" C");
  Serial.println("");

  bno.setExtCrystalUse(true);

  Serial.println("Calibration status values: 0=uncalibrated, 3=fully calibrated");

 /*モーター*/
  pinMode(2,OUTPUT); 
  pinMode(3,OUTPUT);
  
  pinMode(4,OUTPUT); 
  pinMode(5,OUTPUT);
  
  pinMode(6,OUTPUT); 
  pinMode(7,OUTPUT);
   
  pinMode(8,OUTPUT); 
  pinMode(9,OUTPUT);
  
 /*ボール*/
  pinMode(F,INPUT); 
  pinMode(B,INPUT); 
  pinMode(C,INPUT); 
  pinMode(D,INPUT); 
  pinMode(W,INPUT); 
  pinMode(U,INPUT); 
  pinMode(O,INPUT); 
  pinMode(P,INPUT); 

   // Possible vector values can be:
  // - VECTOR_ACCELEROMETER - m/s^2
  // - VECTOR_MAGNETOMETER  - uT
  // - VECTOR_GYROSCOPE     - rad/s
  // - VECTOR_EULER         - degrees
  // - VECTOR_LINEARACCEL   - m/s^2
  // - VECTOR_GRAVITY       - m/s^2
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
 double z= euler.x();
 
}

 
void loop(void)
{
   double f = analogRead(F);
   double b = analogRead(B);
   double c = analogRead(C);
   double d = analogRead(D);
   double w = analogRead(W);
   double u = analogRead(U);
   double o = analogRead(O);
   double p = analogRead(P);

  // Possible vector values can be:
  // - VECTOR_ACCELEROMETER - m/s^2
  // - VECTOR_MAGNETOMETER  - uT
  // - VECTOR_GYROSCOPE     - rad/s
  // - VECTOR_EULER         - degrees
  // - VECTOR_LINEARACCEL   - m/s^2
  // - VECTOR_GRAVITY       - m/s^2
  imu::Vector<3> euler = bno.getVector(Adafruit_BNO055::VECTOR_EULER);
  
 uint8_t system, gyro, accel, mag = 0;
  bno.getCalibration(&system, &gyro, &accel, &mag);
 /*
 double f= A0; 前
 double b= A3; /*左
 double c= A4; /*右*
 double d= A5; /*後ろ/
 double w= 0;/*右斜め前*
 double u= 0;/*右斜め後ろ*
 o
 double p= 0;/*左斜め後ろ/
 double g= 0;
 double h= 0;
 double i= 0;
 double j= 0;
 double x= 0;
 double y= 0; 
 double e= 0;
 */
/*三角関数*/
 g = w*0.7;
 h = u*0.7;
 i = o*0.7;
 j = p*0.7;
 x = b-c;
 y = d-f; 
 e = atan2(x,y)*57;
/*姿勢*/
  double a=euler.x();
  

 
  
  
  if(a>180){
    a=a-360;
  }
  else if(a<-180){
    a=a+360;
  }

/*ボール*/
{if(f>1000,b>1000,c>1000,d>1000,w>1000,u>1000,o>1000,p>1000)
 k = 0;
 l = 0;
 m = 0;
 n = 0;
}
    if(e<10&&e>-10){
      k = 255;
      l = 255;
      m = 255;
      n = 255;
    }
    else if(e>10&&e<30){
      k = 255;
      l = 255;
      m = -255;
      n = -255;               
    }
    else if(e>30&&e<160){
      k = -255;
      l = -255;
      m = -255;
      n = -255;              
    }
    else if(e>160&&e<180){
      k = -255;
      l = -255;
      m = 255;
      n = 255;         
    }
    else if(e<-10&&e>-30){
      k = -255;
      l = -255;
      m = 255;
      n = 255;
    }
   else if(e<-30&&e>-160){
      k = -255;
      l = -255;
      m = -255;
      n = -255;
    }
    else if(e<-160&&e>-180){
      k = 255;
      l = 255;
      m = -255;
      n = -255;
    }
 }
 /*姿勢*/
  a=a*1;
  
  if(a>255){
    a= 255;
  }
  else if(a<-255){
    a= -255;
  }
  
   q=  -a;
   r=  a;
   s=  a;
   v=  -a;
  
  q= q+k;
  r= r+l;
  s= s+m;
  v= v+n;

  if(q>255){
    q= 255;
  }
  else if(q<-255){
    q= -255;
  }
  
  if(r>255){
    r= 255;
  }
  else if(r<-255){
    r= -255;
  }
  
  if(s>255){
    s= 255;
  }
  else if(s<-255){
    s= -255;
  }
  
  if(v>255){
    v= 255;
  }
  else if(v<-255){
    v= -255;
  }
 

  if(q>0){
    analogWrite(2,q);
    analogWrite(3,0);
  }
  else{
    analogWrite(2,0);
    analogWrite(3,-q);
  }
  
  if(r>0){
    analogWrite(4,r);
    analogWrite(5,0);
  }
  else{
    analogWrite(4,0);
    analogWrite(5,-r);
  }
  
  if(s>0){
    analogWrite(6,s);
    analogWrite(7,0);
  }
  else{
    analogWrite(6,0);
    analogWrite(7,-s);
  }
  
  if(v>0){
    analogWrite(9,v);
    analogWrite(8,0);
  }
  else{
    analogWrite(9,0);
    analogWrite(8,-v);
  }
  


 } 
