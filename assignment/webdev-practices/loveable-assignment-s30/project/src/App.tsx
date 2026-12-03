import { useState } from 'react';

interface Plan {
  id: string;
  name: string;
  priceMonthly: number;
  priceAnnual: number;
  description: string;
  features: string[];
  popular?: boolean;
  buttonText: string;
}

const plans: Plan[] = [
  {
    id: 'starter',
    name: 'Starter',
    priceMonthly: 15,
    priceAnnual: 12,
    description: 'Perfect for individuals and side-projects getting started.',
    features: [
      'Up to 3 projects',
      'Basic analytics & reporting',
      'Community support',
      '1GB Cloud Storage',
      'Standard security'
    ],
    buttonText: 'Start Free Trial'
  },
  {
    id: 'pro',
    name: 'Professional',
    priceMonthly: 49,
    priceAnnual: 39,
    description: 'Best for growing teams and scaling businesses.',
    features: [
      'Unlimited projects',
      'Advanced real-time analytics',
      'Priority 24/7 support',
      '50GB Cloud Storage',
      'Custom domains & SSL',
      'Team collaboration tools'
    ],
    popular: true,
    buttonText: 'Get Started Pro'
  },
  {
    id: 'enterprise',
    name: 'Enterprise',
    priceMonthly: 129,
    priceAnnual: 99,
    description: 'Maximum power, dedicated support, and enterprise security.',
    features: [
      'Everything in Professional',
      'Dedicated Account Manager',
      'Custom SLA & uptime guarantee',
      'Unlimited Cloud Storage',
      'Advanced Audit Logs & SSO',
      'Custom integrations'
    ],
    buttonText: 'Contact Sales'
  }
];

export function App() {
  const [isAnnual, setIsAnnual] = useState(false);
  const [selectedPlan, setSelectedPlan] = useState<string | null>(null);
  const [successMessage, setSuccessMessage] = useState<string | null>(null);

  const handleSelectPlan = (plan: Plan) => {
    setSelectedPlan(plan.id);
    setSuccessMessage(`You selected the ${plan.name} plan (${isAnnual ? 'Annual' : 'Monthly'} billing)! 🎉`);
    setTimeout(() => {
      setSuccessMessage(null);
    }, 5000);
  };

  return (
    <main className="pricing-page">
      <header className="pricing-header">
        <span className="badge">Flexible Pricing</span>
        <h1>Choose the right plan for your team</h1>
        <p className="subtitle">
          Simple, transparent pricing. No hidden fees. Upgrade, downgrade, or cancel anytime.
        </p>

        <div className="billing-toggle-container">
          <span className={!isAnnual ? 'active-label' : ''}>Monthly</span>
          <button
            type="button"
            className={`toggle-switch ${isAnnual ? 'annual' : 'monthly'}`}
            onClick={() => setIsAnnual(!isAnnual)}
            aria-label="Toggle annual or monthly billing"
          >
            <div className="toggle-thumb" />
          </button>
          <span className={isAnnual ? 'active-label' : ''}>
            Annual <span className="discount-badge">Save 20%</span>
          </span>
        </div>
      </header>

      {successMessage && (
        <div className="success-banner" role="status">
          {successMessage}
        </div>
      )}

      <div className="pricing-grid">
        {plans.map((plan) => {
          const price = isAnnual ? plan.priceAnnual : plan.priceMonthly;
          const isSelected = selectedPlan === plan.id;

          return (
            <div
              key={plan.id}
              className={`pricing-card ${plan.popular ? 'popular' : ''} ${
                isSelected ? 'selected' : ''
              }`}
            >
              {plan.popular && <div className="popular-badge">Most Popular</div>}
              <div className="card-top">
                <h3>{plan.name}</h3>
                <p className="plan-desc">{plan.description}</p>
                <div className="price-tag">
                  <span className="currency">$</span>
                  <span className="amount">{price}</span>
                  <span className="period">/mo</span>
                </div>
                {isAnnual && (
                  <p className="billed-annually">Billed ${price * 12} annually</p>
                )}
              </div>

              <div className="card-features">
                <p className="features-title">What's included:</p>
                <ul>
                  {plan.features.map((feature, idx) => (
                    <li key={idx}>
                      <svg
                        className="check-icon"
                        viewBox="0 0 24 24"
                        width="16"
                        height="16"
                        stroke="currentColor"
                        strokeWidth="3"
                        fill="none"
                      >
                        <polyline points="20 6 9 17 4 12" />
                      </svg>
                      {feature}
                    </li>
                  ))}
                </ul>
              </div>

              <button
                type="button"
                className={`plan-button ${plan.popular ? 'btn-primary' : 'btn-secondary'}`}
                onClick={() => handleSelectPlan(plan)}
              >
                {plan.buttonText}
              </button>
            </div>
          );
        })}
      </div>

      <footer className="pricing-footer">
        <p>Need a custom plan for a large enterprise? <a href="#contact">Contact our sales team</a></p>
      </footer>
    </main>
  );
}
