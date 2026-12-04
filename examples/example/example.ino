#include <Randuino.h>

Uniformf uniform;
Normalf normal;

void setup()
{
    Serial.begin(115200);
    uniform.init(-1.0f, 1.0f);
    normal.init(0.0f, 0.04f);  // Variance gives a standard deviation of 0.2.
    uniform.reseed(100);
    normal.reseed(101);
}

void loop()
{
    if (Serial.read() != 's')
        return;
    Serial.print("Uniform: ");
    Serial.println(uniform.sample(), 6);
    Serial.print("Normal: ");
    Serial.println(normal.sample(), 6);

#if RANDUINO_HAS_MULTIVARIATE
    static MultivariateNormalf correlated;
    static Eigen::VectorXf output(2);
    if (!correlated.ready()) {
        Eigen::MatrixXf covariance(2, 2);
        covariance << 1.0f, 0.5f, 0.5f, 2.0f;
        if (!correlated.init(Eigen::VectorXf::Zero(2), covariance))
            return;
        correlated.reseed(102);
    }
    if (correlated.sampleInto(output)) {
        Serial.print("Correlated pair: ");
        Serial.print(output(0), 6);
        Serial.print(", ");
        Serial.println(output(1), 6);
    }
#endif
}
