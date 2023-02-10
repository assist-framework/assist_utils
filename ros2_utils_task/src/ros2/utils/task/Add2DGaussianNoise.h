
#include <ros2/flow/model/Base.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/type/RigidTypes.h>
#include <ros2/flow/type/Mat.h>
#include <ros2/flow/type/vector.h>

#include <iostream>
#include <string>
#include <random>
#include <chrono>

namespace ros2::utils {

class Add2DGaussianNoise : public flow::TaskNode
{
    public:
        flow::DataLinkIn<std::vector<Vec2i> > d_input;
		flow::DataLinkOut<std::vector<Vec2i> > d_output;
        flow::Params<bool> d_updateNoise;
		flow::Params<Vec2f> d_bias;
		flow::Params<Vec2f> d_std;

        Add2DGaussianNoise()
        : d_input(initLink(&d_input, "input", "Scheduler"))
        , d_output(initLink(&d_output, "output", "Rotation center"))
        , d_updateNoise(initParams(&d_updateNoise, true,"updateNoise", "Rotation Quaternion"))
        , d_bias(initParams(&d_bias, Vec2f(0,0) , "bias", "Distance "))
        , d_std(initParams(&d_std, Vec2f(1,1), "std", "Range"))
        {
			d_input.addOption(flow::LinkOption::REQUIRED);
			d_output.addOption(flow::LinkOption::REQUIRED);
        }

        virtual void execute() override
        {
            m_distribution_x = std::normal_distribution<double>(d_bias.getValue()[0],d_std.getValue()[0]);
            m_distribution_y = std::normal_distribution<double>(d_bias.getValue()[1],d_std.getValue()[1]);

            if(d_updateNoise.getValue() || (d_input->getValue().size() != m_noise.size()))
            {
                m_noise.resize(d_input->getValue().size());
                for(unsigned i = 0; i<m_noise.size(); ++i)
                {
                    m_noise[i] = Vec2i(std::round(m_distribution_x(m_generator)),std::round(m_distribution_y(m_generator)));
                }
            }
			auto & output = d_output->beginEdit();
            output.resize(d_input->getValue().size());
            for(unsigned i = 0; i<output.size(); ++i)
            {
                output[i] = m_noise[i] + d_input->getValue()[i];
            }
            d_output->endEdit();

        }

private:
    std::random_device m_generator;
    std::normal_distribution<double> m_distribution_x;
    std::normal_distribution<double> m_distribution_y;
    std::vector<Vec2i> m_noise;


};

}
