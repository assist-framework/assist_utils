
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/RigidTypes.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/vector.h>

#include <iostream>
#include <string>
#include <random>
#include <chrono>

namespace assist::utils {

class Add2DGaussianNoise : public core::TaskNode
{
    public:
        core::DataLinkIn<std::vector<Vec2i> > d_input;
		core::DataLinkOut<std::vector<Vec2i> > d_output;
        core::Params<bool> d_updateNoise;
		core::Params<Vec2f> d_bias;
		core::Params<Vec2f> d_std;

        Add2DGaussianNoise()
        : d_input(initLink(&d_input, "input", "Scheduler"))
        , d_output(initLink(&d_output, "output", "Rotation center"))
        , d_updateNoise(initParams(&d_updateNoise, true,"updateNoise", "Rotation Quaternion"))
        , d_bias(initParams(&d_bias, Vec2f(0,0) , "bias", "Distance "))
        , d_std(initParams(&d_std, Vec2f(1,1), "std", "Range"))
        {
            installTask("Compute", std::bind(&Add2DGaussianNoise::execute,this,std::placeholders::_1))
            .addRequirements(core::TaskRequirement_Connected::create({&d_output,&d_input}))
            .addInputs(core::TaskInput_OnModification::create({&d_input}))
            .addInputs(core::TaskInput_OnTaskValidation::create())
            ;
		}

        virtual void execute(core::TaskEvent* ) {
            m_distribution_x = std::normal_distribution<double>(d_bias.getValue()[0],d_std.getValue()[0]);
            m_distribution_y = std::normal_distribution<double>(d_bias.getValue()[1],d_std.getValue()[1]);

            if(d_updateNoise.getValue() || (d_input.getValue().size() != m_noise.size()))
            {
                m_noise.resize(d_input.getValue().size());
                for(unsigned i = 0; i<m_noise.size(); ++i)
                {
                    m_noise[i] = Vec2i(std::round(m_distribution_x(m_generator)),std::round(m_distribution_y(m_generator)));
                }
            }
            auto & output = d_output.beginEdit();
            output.resize(d_input.getValue().size());
            for(unsigned i = 0; i<output.size(); ++i)
            {
                output[i] = m_noise[i] + d_input.getValue()[i];
            }
            d_output.endEdit();

        }

private:
    std::random_device m_generator;
    std::normal_distribution<double> m_distribution_x;
    std::normal_distribution<double> m_distribution_y;
    std::vector<Vec2i> m_noise;


};

}
