#include "esphome.h"


class SDMComponent : public PollingComponent {
public:
  SDM sdm = SDM(Serial);
   
  Sensor *sdm_errors = new Sensor();			
  Sensor *sdm_errors_count = new Sensor();		
  Sensor *sdm_success_count = new Sensor();		
  

  Sensor *voltage_sensorAVG = new Sensor();//total mean
  Sensor *voltage_sensorL1 = new Sensor();
  Sensor *voltage_sensorL2 = new Sensor();
  Sensor *voltage_sensorL3 = new Sensor();
  
    
  Sensor *current_sensorSUM = new Sensor();//total sum
  Sensor *current_sensorL1 = new Sensor();
  Sensor *current_sensorL2 = new Sensor();
  Sensor *current_sensorL3 = new Sensor();
  Sensor *current_sensorAVG = new Sensor();

  Sensor *power_sensorSUM = new Sensor(); // Total sum
  Sensor *power_sensorL1 = new Sensor();
  Sensor *power_sensorL2 = new Sensor();
  Sensor *power_sensorL3 = new Sensor();

  Sensor *import_sensorL1 = new Sensor();
  Sensor *import_sensorL2 = new Sensor();
  Sensor *import_sensorL3 = new Sensor();

  Sensor *export_active_sensorSUM = new Sensor();     // export ACTIV ... pretok
  Sensor *export_active_sensorL1 = new Sensor();
  Sensor *export_active_sensorL2 = new Sensor();
  Sensor *export_active_sensorL3 = new Sensor(); 


  Sensor *total_energy_sensorL1 = new Sensor();
  Sensor *total_energy_sensorL2 = new Sensor();
  Sensor *total_energy_sensorL3 = new Sensor();  

  Sensor *hz_sensor = new Sensor();         //HZ

  Sensor *va_reactive_sensorSUM = new Sensor();     // REACTIV 
  Sensor *va_reactive_sensorL1 = new Sensor();
  Sensor *va_reactive_sensorL2 = new Sensor();
  Sensor *va_reactive_sensorL3 = new Sensor();  
  Sensor *import_total = new Sensor(); // all kwh sum

  SDMComponent() : PollingComponent(4000) {}

  void setup() override {
    ESP_LOGD("SDM630", "Setup completed");
  }

  void update() override {
    ESP_LOGD("SDM630", "Start reading");
	
	uint16_t lasterror = sdm.getErrCode(false);
	sdm_errors->publish_state(lasterror);
	
	
	uint16_t cnterrors = sdm.getErrCount(false);
	sdm_errors_count->publish_state(cnterrors);
	
	uint16_t cntsuccess = sdm.getSuccCount(false);
    sdm_success_count->publish_state(cntsuccess);

    float vasum = sdm.readVal(SDM_TOTAL_SYSTEM_REACTIVE_POWER); // VA Reactive Energy
    float var1 = sdm.readVal(SDM_PHASE_1_REACTIVE_POWER ); 
    float var2 = sdm.readVal(SDM_PHASE_2_REACTIVE_POWER ); 
    float var3 = sdm.readVal(SDM_PHASE_3_REACTIVE_POWER ); 
    va_reactive_sensorSUM->publish_state(vasum);
    va_reactive_sensorL1->publish_state(var1);
    va_reactive_sensorL2->publish_state(var2);
    va_reactive_sensorL3->publish_state(var3);
  
    float te1 = sdm.readVal(SDM_L1_TOTAL_ACTIVE_ENERGY); // Total Energy Kwh
    float te2 = sdm.readVal(SDM_L2_TOTAL_ACTIVE_ENERGY); 
    float te3 = sdm.readVal(SDM_L3_TOTAL_ACTIVE_ENERGY);
    float timp = sdm.readVal(SDM_IMPORT_ACTIVE_ENERGY);
    total_energy_sensorL1->publish_state(te1);
    total_energy_sensorL2->publish_state(te2);
    total_energy_sensorL3->publish_state(te3);
    import_total->publish_state(timp);


    float eas = sdm.readVal(SDM_EXPORT_ACTIVE_ENERGY); // Export Active Energy (pretok)
    float ea1 = sdm.readVal(SDM_L1_EXPORT_ACTIVE_ENERGY); 
    float ea2 = sdm.readVal(SDM_L2_EXPORT_ACTIVE_ENERGY); 
    float ea3 = sdm.readVal(SDM_L3_EXPORT_ACTIVE_ENERGY); 
    export_active_sensorSUM->publish_state(eas);
    export_active_sensorL1->publish_state(ea1);
    export_active_sensorL2->publish_state(ea2);
    export_active_sensorL3->publish_state(ea3);



    float hzf = sdm.readVal(SDM_FREQUENCY); // HZ
    hz_sensor->publish_state(hzf);

    float voltageAVG = sdm.readVal(SDM_AVERAGE_L_TO_N_VOLTS);//voltage   
    float voltage1 = sdm.readVal(SDM_PHASE_1_VOLTAGE);
    float voltage2 = sdm.readVal(SDM_PHASE_2_VOLTAGE);
    float voltage3 = sdm.readVal(SDM_PHASE_3_VOLTAGE);
    ESP_LOGD("SDM630", "Voltages %f %f %f  avg  %f", voltage1, voltage2, voltage3,voltageAVG);
    voltage_sensorAVG->publish_state(voltageAVG);
    voltage_sensorL1->publish_state(voltage1);
    voltage_sensorL2->publish_state(voltage2);
    voltage_sensorL3->publish_state(voltage3);
   
    float currentSUM = sdm.readVal(SDM_SUM_LINE_CURRENT);//Current
    float currentL1 = sdm.readVal(SDM_PHASE_1_CURRENT);
    float currentL2 = sdm.readVal(SDM_PHASE_2_CURRENT);
    float currentL3 = sdm.readVal(SDM_PHASE_3_CURRENT);
    float currentAVG = sdm.readVal(SDM_AVERAGE_LINE_CURRENT);
    current_sensorSUM->publish_state(currentSUM);
    current_sensorL1->publish_state(currentL1);
    current_sensorL2->publish_state(currentL2);
    current_sensorL3->publish_state(currentL3);
    current_sensorAVG->publish_state(currentAVG);


    float powerSUM = sdm.readVal(SDM_TOTAL_SYSTEM_POWER);//power
    float power1 = sdm.readVal(SDM_PHASE_1_POWER);
    float power2 = sdm.readVal(SDM_PHASE_2_POWER);
    float power3 = sdm.readVal(SDM_PHASE_3_POWER);
    power_sensorSUM->publish_state(powerSUM);
    power_sensorL1->publish_state(power1);    
    power_sensorL2->publish_state(power2);
    power_sensorL3->publish_state(power3);    

    float import1 = sdm.readVal(SDM_L1_IMPORT_ACTIVE_ENERGY);//import 
    float import2 = sdm.readVal(SDM_L2_IMPORT_ACTIVE_ENERGY);
    float import3 = sdm.readVal(SDM_L3_IMPORT_ACTIVE_ENERGY);
    ESP_LOGD("SDM630", "Imports %f %f %f", import1, import2, import3);
    import_sensorL1->publish_state(import1);
    import_sensorL2->publish_state(import2);
    import_sensorL3->publish_state(import3);


    ESP_LOGD("SDM630", "End reading");
  }
};
/*
class SDM120Component : public PollingComponent {
public:
  SDM sdm = SDM(Serial , 9600, NOT_A_PIN, SERIAL_8N1, false);

  Sensor *voltage_sensor = new Sensor();

  Sensor *current_sensor = new Sensor();

  Sensor *power_sensor = new Sensor(); 
  Sensor *ACTIVE_APPARENT_POWER = new Sensor();
  Sensor *REACTIVE_APPARENT_POWER = new Sensor();
  Sensor *POWER_FACTOR = new Sensor();
  Sensor *FREQUENCY = new Sensor();
  Sensor *IMPORT_ACTIVE_ENERGY = new Sensor();
  Sensor *EXPORT_ACTIVE_ENERGY = new Sensor(); //pretok
  Sensor *TOTAL_ACTIVE_ENERGY = new Sensor();

  SDM120Component() : PollingComponent(15000) {}

  void setup() override {
    ESP_LOGD("SDM120", "Setup completed");
  }


  void update() override {
    ESP_LOGD("SDM120", "Start reading");
  
    float voltage = sdm.readVal(SDM120C_VOLTAGE); //voltage  
    voltage_sensor->publish_state(voltage);
    float current = sdm.readVal(SDM120C_CURRENT);//Current
    current_sensor->publish_state(current);
    float power = sdm.readVal(SDM120C_POWER);//power
    power_sensor->publish_state(power);
    float aap = sdm.readVal(SDM120C_ACTIVE_APPARENT_POWER);//SDM120C_ACTIVE_APPARENT_POWER  
    ACTIVE_APPARENT_POWER->publish_state(aap);
    float rap = sdm.readVal(SDM120C_REACTIVE_APPARENT_POWER);//SDM120C_REACTIVE_APPARENT_POWER
    REACTIVE_APPARENT_POWER->publish_state(rap);
    float pf = sdm.readVal(SDM120C_POWER_FACTOR);//SDM120C_POWER_FACTOR
    POWER_FACTOR->publish_state(pf);
    float fre = sdm.readVal(SDM120C_FREQUENCY);//SDM120C_FREQUENCY
    FREQUENCY->publish_state(fre); 
    float iae = sdm.readVal(SDM120C_IMPORT_ACTIVE_ENERGY);//SDM120C_IMPORT_ACTIVE_ENERGY   
    IMPORT_ACTIVE_ENERGY->publish_state(iae);
    float eae = sdm.readVal(SDM120C_EXPORT_ACTIVE_ENERGY);//SDM120C_EXPORT_ACTIVE_ENERGY
    EXPORT_ACTIVE_ENERGY->publish_state(eae);
    float tae = sdm.readVal(SDM120C_TOTAL_ACTIVE_ENERGY);//SDM120C_TOTAL_ACTIVE_ENERGY
    TOTAL_ACTIVE_ENERGY->publish_state(tae);
    ESP_LOGD("SDM120", "End reading");
  }
};
*/