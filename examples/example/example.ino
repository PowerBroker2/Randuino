#include "Randuino.h"

void printVector(const Eigen::VectorXf& v) {
    for(int i=0;i<v.size();i++){
        Serial.print(v(i));
        if(i<v.size()-1) Serial.print(", ");
    }
    Serial.println();
}

void setup() {
    Serial.begin(115200);
    while(!Serial);

    Serial.println("=== Testing float distributions with seeds ===");

    // ---- Show generated seeds ----
    Serial.print("Generated seed 1: "); Serial.println(generateSeed());
    Serial.print("Generated seed 2: "); Serial.println(generateSeed());
    Serial.print("Generated seed 3: "); Serial.println(generateSeed());
    Serial.println();

    // ---- Hardcoded seed for repeatability ----
    uint32_t hardcodedSeed = 123456789;
    Serial.print("Using hardcoded seed for all distributions: "); Serial.println(hardcodedSeed);
    Serial.println();

    // ---- Single-variable uniform ----
    Uniformf u;
    u.init(-1.0f, 1.0f);
    u.reseed(hardcodedSeed); // apply repeatable seed
    float su = u.sample();
    Serial.println("Uniformf details:");
    Serial.println("  min=-1.0, max=1.0");
    Serial.print("  sample: "); Serial.println(su);
    Serial.print("  PDF: "); Serial.println(u.pdf(su));
    Serial.println();

    // ---- Multivariate uniform ----
    MultivariateUniformf mu;
    Eigen::VectorXf min(3), max(3);
    min << 0.0f, 0.0f, 0.0f;
    max << 1.0f, 2.0f, 3.0f;
    mu.init(min, max);
    mu.reseed(hardcodedSeed);
    Eigen::VectorXf smu = mu.sample();
    Serial.println("MultivariateUniformf details:");
    Serial.print("  min: "); printVector(min);
    Serial.print("  max: "); printVector(max);
    Serial.print("  sample: "); printVector(smu);
    Serial.print("  PDF: "); Serial.println(mu.pdf(smu));
    Serial.println();

    // ---- Single-variable normal ----
    Normalf n;
    n.init(0.0f, 1.0f);
    n.reseed(hardcodedSeed);
    float sn = n.sample();
    Serial.println("Normalf details:");
    Serial.println("  mean=0.0, std=1.0");
    Serial.print("  sample: "); Serial.println(sn);
    Serial.print("  PDF: "); Serial.println(n.pdf(sn));
    Serial.println();

    // ---- Multivariate normal ----
    MultivariateNormalf mn;
    Eigen::VectorXf mean(2);
    mean << 0.0f, 0.0f;
    Eigen::MatrixXf cov(2,2);
    cov << 1.0f, 0.5f,
           0.5f, 2.0f;
    mn.init(mean, cov);
    mn.reseed(hardcodedSeed);
    Eigen::VectorXf smn = mn.sample();
    Serial.println("MultivariateNormalf details:");
    Serial.print("  mean: "); printVector(mean);
    Serial.println("  cov:");
    for(int i=0;i<cov.rows();i++){
        for(int j=0;j<cov.cols();j++){
            Serial.print(cov(i,j));
            if(j<cov.cols()-1) Serial.print(", ");
        }
        Serial.println();
    }
    Serial.print("  sample: "); printVector(smn);
    Serial.print("  PDF: "); Serial.println(mn.pdf(smn));
}

void loop() {
    // nothing
}
